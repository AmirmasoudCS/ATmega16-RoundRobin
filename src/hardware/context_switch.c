
#include "context_switch.h"

#include "../kernel/scheduler.h"
#include "../policies/round_robin.h"

#include <stddef.h>

uint8_t *ContextSwitch_SelectNextStack(uint8_t *current_sp)
{
    ProcessControlBlock *current = Scheduler_GetCurrent();

    /*
     * Save the interrupted process stack pointer.
     */
    if (current != NULL)
    {
        current->saved_sp = current_sp;
    }

    /*
     * If no process is currently running,
     * select the first ready process.
     */
    if (current == NULL)
    {
        ProcessControlBlock *next = Scheduler_SelectNext();

        if (next != NULL)
            return next->saved_sp;

        return current_sp;
    }

    /*
     * Check whether the current time quantum expired.
     */
    if (RoundRobin_OnTick())
    {
        ProcessControlBlock *next = RoundRobin_SelectNext();

        if (next != NULL)
            return next->saved_sp;
    }

    /*
     * Continue executing the current process.
     */
    return current->saved_sp;
}
