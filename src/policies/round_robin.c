
#include "round_robin.h"
#include "../kernel/scheduler.h"
#include <stddef.h>

static uint8_t elapsed_ticks = 0;

void RoundRobin_Init(void)
{
    elapsed_ticks = 0;
}

void RoundRobin_ResetQuantum(void)
{
    elapsed_ticks = 0;
}

uint8_t RoundRobin_OnTick(void)
{
    if (Scheduler_GetCurrent() == NULL)
        return 0;

    elapsed_ticks++;

    if (elapsed_ticks >= RR_TICKS_PER_QUANTUM)
    {
        elapsed_ticks = 0;
        return 1;
    }

    return 0;
}

ProcessControlBlock *RoundRobin_SelectNext(void)
{
    ProcessControlBlock *current = Scheduler_GetCurrent();

    if (current != NULL)
    {
        if (!Scheduler_RequeueCurrent())
            return current;
    }

    return Scheduler_SelectNext();
}
