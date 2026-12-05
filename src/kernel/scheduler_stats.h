#ifndef SCHEDULER_STATS_H
#define SCHEDULER_STATS_H

#include <stdint.h>
#include "process.h"

typedef struct
{
    uint32_t total_ticks;
    uint32_t context_switches;
    uint8_t  last_task_pid;   /* PID of the last non-idle task that ran */
    uint32_t task_ticks[PROCESS_MAX_COUNT];
    uint32_t task_dispatches[PROCESS_MAX_COUNT];
} SchedulerStats;

void SchedulerStats_Init(void);

void SchedulerStats_OnTick(ProcessControlBlock *current);

void SchedulerStats_OnSwitch(ProcessControlBlock *next);

void SchedulerStats_GetSnapshot(SchedulerStats *snapshot);

#endif