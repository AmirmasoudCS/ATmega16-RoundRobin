#ifndef ROUND_ROBIN_H
#define ROUND_ROBIN_H

#include <stdint.h>

/* One timer tick is about 10 ms, so the quantum is about 100 ms. */
#define RR_QUANTUM_TICKS 10

void RoundRobin_Init(void);

/* Start a new quantum (called whenever a process is dispatched). */
void RoundRobin_ResetQuantum(void);

/*
 * Call once per tick for the running process.
 * Returns 1 when its quantum has just expired (and starts a new one).
 */
uint8_t RoundRobin_OnTick(void);

#endif