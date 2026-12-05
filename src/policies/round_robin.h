
#ifndef ROUND_ROBIN_H
#define ROUND_ROBIN_H

#include <stdint.h>
#include "../kernel/process.h"

#define RR_TICKS_PER_QUANTUM 10

void RoundRobin_Init(void);

uint8_t RoundRobin_OnTick(void);

void RoundRobin_ResetQuantum(void);

ProcessControlBlock *RoundRobin_SelectNext(void);

#endif
