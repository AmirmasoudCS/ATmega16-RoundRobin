#include "scheduler.h"

#include "queue.h"
#include "scheduler_stats.h"
#include "../policies/round_robin.h"
#include "../hardware/timer.h"
#include "../hardware/context_switch.h"

#include <stddef.h>
#include <avr/interrupt.h>
#include <avr/io.h>

static ProcessQueue ready_queue;
static ProcessControlBlock *volatile current_process = NULL;
static ProcessControlBlock *idle_process = NULL;
static volatile uint32_t tick_count = 0;

/* Crash diagnostics: .noinit variables keep their value across a restart. */
volatile uint16_t debug_last_tick __attribute__((section(".noinit")));
volatile uint16_t debug_last_sp   __attribute__((section(".noinit")));
volatile uint8_t  debug_last_pid  __attribute__((section(".noinit")));

static uint8_t *Scheduler_Finish(const ProcessControlBlock *process, uint8_t *sp)
{
    debug_last_tick = (uint16_t)tick_count;
    debug_last_sp = (uint16_t)(uintptr_t)sp;
    debug_last_pid = process->pid;
    return sp;
}

void Scheduler_Init(void)
{
    Queue_Init(&ready_queue);
    current_process = NULL;
    idle_process = NULL;
    tick_count = 0;
}

uint8_t Scheduler_AddProcess(ProcessControlBlock *process)
{
    if (process == NULL)
        return 0;

    return Queue_Enqueue(&ready_queue, process);
}

void Scheduler_SetIdle(ProcessControlBlock *process)
{
    idle_process = process;
}

void Scheduler_Start(void)
{
    cli();

    ProcessControlBlock *first = Queue_Dequeue(&ready_queue);

    if (first == NULL)
        first = idle_process;

    if (first == NULL)
    {
        while (1)
        {
        }
    }

    first->state = PROCESS_RUNNING;
    current_process = first;
    SchedulerStats_OnDispatch(first->pid, first != idle_process);
    RoundRobin_ResetQuantum();

    Timer_Init();
    Timer_Start();

    ContextSwitch_Start(first->saved_sp);
}

/* Move every sleeping process whose time has come back to the ready queue. */
static void Scheduler_WakeSleepers(void)
{
    for (uint8_t i = 0; i < PROCESS_MAX_COUNT; i++)
    {
        ProcessControlBlock *process = Process_GetByIndex(i);

        if (process == NULL || process->state != PROCESS_BLOCKED)
            continue;

        if ((int32_t)(tick_count - process->wakeup_tick) >= 0)
        {
            process->state = PROCESS_READY;
            Queue_Enqueue(&ready_queue, process);
        }
    }
}

/* Runs inside the timer interrupt, so interrupts are already disabled. */
uint8_t *Scheduler_Tick(uint8_t *current_sp)
{
    ProcessControlBlock *current = current_process;
    ProcessControlBlock *next;
    uint8_t switch_needed;

    if (current == NULL)
        return current_sp;

    current->saved_sp = current_sp;

    tick_count++;
    SchedulerStats_OnTick(current->pid);
    Scheduler_WakeSleepers();

    if (current->state != PROCESS_RUNNING)
    {
        /* The task blocked itself (or was woken in this very tick). */
        switch_needed = 1;
    }
    else if (current == idle_process)
    {
        /* Idle gives way as soon as anything is ready. */
        switch_needed = !Queue_IsEmpty(&ready_queue);
    }
    else if (RoundRobin_OnTick())
    {
        /* Quantum used up: switch only if somebody else is waiting. */
        switch_needed = !Queue_IsEmpty(&ready_queue);
    }
    else
    {
        switch_needed = 0;
    }

    if (!switch_needed)
        return Scheduler_Finish(current, current_sp);

    if (current->state == PROCESS_RUNNING)
    {
        current->state = PROCESS_READY;

        if (current != idle_process)
            Queue_Enqueue(&ready_queue, current);
    }

    next = Queue_Dequeue(&ready_queue);

    if (next == NULL)
        next = idle_process;

    next->state = PROCESS_RUNNING;

    if (next != current)
        SchedulerStats_OnDispatch(next->pid, next != idle_process);

    RoundRobin_ResetQuantum();
    current_process = next;

    return Scheduler_Finish(next, next->saved_sp);
}

void Scheduler_Delay(uint16_t ticks)
{
    if (ticks == 0)
        return;

    uint8_t sreg = SREG;
    cli();

    ProcessControlBlock *self = current_process;

    if (self == NULL)
    {
        SREG = sreg;
        return;
    }

    self->wakeup_tick = tick_count + ticks;
    self->state = PROCESS_BLOCKED;

    SREG = sreg;

    /*
     * The next timer tick moves the CPU to another process. This task is
     * resumed (and its state becomes RUNNING again) once its delay is over.
     */
    while (self->state != PROCESS_RUNNING)
    {
    }
}

uint16_t Scheduler_GetTick16(void)
{
    uint8_t sreg = SREG;
    cli();

    uint16_t value = (uint16_t)tick_count;

    SREG = sreg;
    return value;
}