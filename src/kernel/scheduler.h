
#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>
#include "process.h"

void Scheduler_Init(void);

uint8_t Scheduler_AddProcess(ProcessControlBlock *process);
uint8_t Scheduler_RequeueCurrent(void);

ProcessControlBlock *Scheduler_SelectNext(void);
ProcessControlBlock *Scheduler_GetCurrent(void);

void Scheduler_SetCurrent(ProcessControlBlock *process);

/* Called once per Timer1 tick from the context-switch handler. */
void Scheduler_OnTick(void);

/* Put the current process to sleep for a number of timer ticks. */
void Scheduler_DelayTicks(uint32_t ticks);

#endif
