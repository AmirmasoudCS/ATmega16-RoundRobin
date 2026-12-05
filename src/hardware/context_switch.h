
#ifndef CONTEXT_SWITCH_H
#define CONTEXT_SWITCH_H

#include <stdint.h>
#include "../kernel/process.h"

/*
 * Start execution using the initial stack of a process.
 * This function does not return.
 */
void ContextSwitch_Start(uint8_t *initial_sp)
    __attribute__((noreturn));

/*
 * Save the current stack pointer and select
 * the stack pointer of the next process.
 */
uint8_t *ContextSwitch_SelectNextStack(uint8_t *current_sp);

#endif
