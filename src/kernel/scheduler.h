#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>
#include "process.h"

void Scheduler_Init(void);

/* Put a process into the ready queue (before Scheduler_Start only). */
uint8_t Scheduler_AddProcess(ProcessControlBlock *process);

/* The idle process runs only when nothing else is ready. It is not queued. */
void Scheduler_SetIdle(ProcessControlBlock *process);

/* Start the timer and jump into the first process. Does not return. */
void Scheduler_Start(void) __attribute__((noreturn));

/*
 * Called from the timer interrupt with the stack pointer of the interrupted
 * process. Returns the stack pointer of the process to resume.
 */
uint8_t *Scheduler_Tick(uint8_t *current_sp);

/* Block the calling task for the given number of ticks (about 10 ms each). */
void Scheduler_Delay(uint16_t ticks);

/* Low 16 bits of the tick counter (safe to call from tasks and ISRs). */
uint16_t Scheduler_GetTick16(void);

/* Diagnostics kept in .noinit memory (valid after a restart). */
extern volatile uint16_t debug_last_tick;
extern volatile uint16_t debug_last_sp;
extern volatile uint8_t  debug_last_pid;

#endif