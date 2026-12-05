#include "round_robin.h"

static uint8_t quantum_left = RR_QUANTUM_TICKS;

void RoundRobin_Init(void)
{
    quantum_left = RR_QUANTUM_TICKS;
}

void RoundRobin_ResetQuantum(void)
{
    quantum_left = RR_QUANTUM_TICKS;
}

uint8_t RoundRobin_OnTick(void)
{
    if (quantum_left > 0)
        quantum_left--;

    if (quantum_left == 0)
    {
        quantum_left = RR_QUANTUM_TICKS;
        return 1;
    }

    return 0;
}