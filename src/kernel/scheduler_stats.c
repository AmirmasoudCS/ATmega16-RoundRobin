#include "scheduler_stats.h"

#include <avr/interrupt.h>
#include <avr/io.h>

static volatile SchedulerStats stats;

void SchedulerStats_Init(void)
{
    uint8_t sreg = SREG;
    cli();

    stats.total_ticks = 0;
    stats.context_switches = 0;
    stats.last_task_pid = 0;

    for (uint8_t i = 0; i < PROCESS_MAX_COUNT; i++)
        stats.task_ticks[i] = 0;

    SREG = sreg;
}

void SchedulerStats_OnTick(uint8_t running_pid)
{
    stats.total_ticks++;

    if (running_pid >= 1 && running_pid <= PROCESS_MAX_COUNT)
        stats.task_ticks[running_pid - 1]++;
}

void SchedulerStats_OnDispatch(uint8_t pid, uint8_t is_application_task)
{
    stats.context_switches++;

    if (is_application_task)
        stats.last_task_pid = pid;
}

void SchedulerStats_GetSnapshot(SchedulerStats *snapshot)
{
    uint8_t sreg = SREG;
    cli();

    snapshot->total_ticks = stats.total_ticks;
    snapshot->context_switches = stats.context_switches;
    snapshot->last_task_pid = stats.last_task_pid;

    for (uint8_t i = 0; i < PROCESS_MAX_COUNT; i++)
        snapshot->task_ticks[i] = stats.task_ticks[i];

    SREG = sreg;
}