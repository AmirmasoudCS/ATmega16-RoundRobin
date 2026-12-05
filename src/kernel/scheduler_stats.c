#include "scheduler_stats.h"

#include <stddef.h>
#include <avr/interrupt.h>
#include <avr/io.h>

static volatile SchedulerStats stats;

void SchedulerStats_Init(void)
{
    uint8_t previous_sreg = SREG;
    cli();

    stats.total_ticks = 0;
    stats.context_switches = 0;
    stats.last_task_pid = 0;

    for (uint8_t i = 0; i < PROCESS_MAX_COUNT; i++)
    {
        stats.task_ticks[i] = 0;
        stats.task_dispatches[i] = 0;
    }

    SREG = previous_sreg;
}

void SchedulerStats_OnTick(ProcessControlBlock *current)
{
    stats.total_ticks++;

    if (current == NULL)
        return;

    /* Priority 0 is the idle task; remember only real application tasks. */
    if (current->priority > 0)
        stats.last_task_pid = current->pid;

    if (current->pid >= 1 && current->pid <= PROCESS_MAX_COUNT)
    {
        stats.task_ticks[current->pid - 1]++;
    }
}

void SchedulerStats_OnSwitch(ProcessControlBlock *next)
{
    if (next == NULL)
        return;

    if (next->pid < 1 || next->pid > PROCESS_MAX_COUNT)
        return;

    stats.context_switches++;
    stats.task_dispatches[next->pid - 1]++;
}

void SchedulerStats_GetSnapshot(SchedulerStats *snapshot)
{
    if (snapshot == NULL)
        return;

    uint8_t previous_sreg = SREG;
    cli();

    snapshot->total_ticks = stats.total_ticks;
    snapshot->context_switches = stats.context_switches;
    snapshot->last_task_pid = stats.last_task_pid;

    for (uint8_t i = 0; i < PROCESS_MAX_COUNT; i++)
    {
        snapshot->task_ticks[i] = stats.task_ticks[i];
        snapshot->task_dispatches[i] = stats.task_dispatches[i];
    }

    SREG = previous_sreg;
}