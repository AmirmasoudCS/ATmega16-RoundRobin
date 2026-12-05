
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

    /* Update scheduler time and wake sleeping processes. */
    Scheduler_OnTick();

    /* Count this timer interrupt and its running process. */
    SchedulerStats_OnTick(current);

    /*
     * A blocked or otherwise non-running process must not
     * be requeued as a normal ready process.
     */
    if (current != NULL && current->state != PROCESS_RUNNING)
    {
        Process_SetCurrent(NULL);
        RoundRobin_ResetQuantum();

        ProcessControlBlock *next = Scheduler_SelectNext();

        if (next != NULL)
        {
            if (next != current)
                SchedulerStats_OnSwitch(next);

            return next->saved_sp;
        }

        return current_sp;
    }

    /* Handle the initial selection if no task is running. */
    if (current == NULL)
    {
        ProcessControlBlock *next = Scheduler_SelectNext();

        if (next != NULL)
            return next->saved_sp;

        return current_sp;
    }

    /* Check whether the current quantum has expired. */
    if (RoundRobin_OnTick())
    {
        ProcessControlBlock *next = RoundRobin_SelectNext();

        if (next != NULL)
        {
            if (next != current)
                SchedulerStats_OnSwitch(next);

            return next->saved_sp;
        }
    }

    return current->saved_sp;
}
