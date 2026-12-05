
#include "context_switch.h"

#include "../kernel/scheduler.h"
#include "../kernel/scheduler_stats.h"
#include "../policies/round_robin.h"

#include <stddef.h>

uint8_t *ContextSwitch_SelectNextStack(uint8_t *current_sp)
{
    ProcessControlBlock *current = Scheduler_GetCurrent();

    /* Save the current task's stack pointer. */
    if (current != NULL)
    {
        current->saved_sp = current_sp;
    }

    /* Count this timer interrupt and the task that was running. */
    SchedulerStats_OnTick(current);

    /* Handle the initial selection if no task is running. */
    if (current == NULL)
    {
        ProcessControlBlock *next = Scheduler_SelectNext();

        if (next != NULL)
            return next->saved_sp;

        return current_sp;
    }

    /* Check whether the current time quantum has expired. */
    if (RoundRobin_OnTick())
    {
        ProcessControlBlock *next = RoundRobin_SelectNext();

        if (next != NULL)
        {
            /* Count only an actual change of running process. */
            if (next != current)
            {
                SchedulerStats_OnSwitch(next);
            }

            return next->saved_sp;
        }
    }

    return current->saved_sp;
}
