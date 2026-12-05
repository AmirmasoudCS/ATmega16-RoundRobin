#ifndef SCHEDULER_STATS_H
#define SCHEDULER_STATS_H

#include <stdint.h>
#include "process.h"

typedef struct
{
    uint32_t total_ticks;
    uint32_t context_switches;
    uint16_t task_ticks[PROCESS_MAX_COUNT];  /* ticks spent running, indexed by pid-1 */
    uint8_t  last_task_pid;                  /* last non-idle process dispatched */
} SchedulerStats;

void SchedulerStats_Init(void);

/* Called from the timer interrupt for the process that was running. */
void SchedulerStats_OnTick(uint8_t running_pid);

/* Called from the scheduler whenever a different process gets the CPU. */
void SchedulerStats_OnDispatch(uint8_t pid, uint8_t is_application_task);

/* Copy all counters atomically. */
void SchedulerStats_GetSnapshot(SchedulerStats *snapshot);

#endif