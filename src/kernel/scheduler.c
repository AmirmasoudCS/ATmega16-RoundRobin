
#include "scheduler.h"
#include "queue.h"

#include <stddef.h>
#include <stdint.h>
#include <avr/interrupt.h>
#include <avr/io.h>

static ProcessQueue ready_queue;
static volatile uint32_t scheduler_ticks = 0;

void Scheduler_Init(void)
{
    Queue_Init(&ready_queue);
    Process_SetCurrent(NULL);
    scheduler_ticks = 0;
}

uint8_t Scheduler_AddProcess(ProcessControlBlock *process)
{
    if (process == NULL || process->state != PROCESS_NEW)
        return 0;

    if (!Queue_Enqueue(&ready_queue, process))
        return 0;

    process->state = PROCESS_READY;
    return 1;
}

uint8_t Scheduler_RequeueCurrent(void)
{
    ProcessControlBlock *current = Process_GetCurrent();

    if (current == NULL || current->state != PROCESS_RUNNING)
        return 0;

    current->state = PROCESS_READY;

    if (!Queue_Enqueue(&ready_queue, current))
    {
        current->state = PROCESS_RUNNING;
        return 0;
    }

    Process_SetCurrent(NULL);
    return 1;
}

ProcessControlBlock *Scheduler_SelectNext(void)
{
    ProcessControlBlock *next_process = Queue_Dequeue(&ready_queue);

    if (next_process == NULL)
        return NULL;

    next_process->state = PROCESS_RUNNING;
    Process_SetCurrent(next_process);

    return next_process;
}

ProcessControlBlock *Scheduler_GetCurrent(void)
{
    return Process_GetCurrent();
}

void Scheduler_SetCurrent(ProcessControlBlock *process)
{
    Process_SetCurrent(process);
}

/* Advance scheduler time and wake expired processes. */
void Scheduler_OnTick(void)
{
    scheduler_ticks++;

    for (uint8_t i = 0; i < PROCESS_MAX_COUNT; i++)
    {
        ProcessControlBlock *process = Process_GetByIndex(i);

        if (process == NULL || process->state != PROCESS_BLOCKED)
            continue;

        if ((int32_t)(scheduler_ticks - process->wakeup_tick) >= 0)
        {
            if (Queue_Enqueue(&ready_queue, process))
            {
                process->state = PROCESS_READY;
            }
        }
    }
}

/* Block the current process until its requested wake-up tick. */
void Scheduler_DelayTicks(uint32_t ticks)
{
    if (ticks == 0)
        return;

    uint8_t previous_sreg = SREG;
    cli();

    ProcessControlBlock *current = Scheduler_GetCurrent();

    if (current == NULL || current->state != PROCESS_RUNNING)
    {
        SREG = previous_sreg;
        return;
    }

    current->wakeup_tick = scheduler_ticks + ticks;
    current->state = PROCESS_BLOCKED;

    SREG = previous_sreg;

    /*
     * The next timer interrupt will switch to another process.
     * This stack frame remains suspended until this process
     * is selected again by the scheduler.
     */
    while (current->state != PROCESS_RUNNING)
    {
        /* Wait for the context switch to resume this process. */
    }
}
