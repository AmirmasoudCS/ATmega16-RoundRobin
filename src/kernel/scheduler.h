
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

#endif
