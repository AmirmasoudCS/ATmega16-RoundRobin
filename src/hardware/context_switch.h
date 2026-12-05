#ifndef CONTEXT_SWITCH_H
#define CONTEXT_SWITCH_H

#include <stdint.h>

/*
 * Load the given stack pointer, restore the register frame stored on it and
 * jump into the process with RETI. Does not return.
 */
void ContextSwitch_Start(uint8_t *initial_sp) __attribute__((noreturn));

/*
 * Called by the Timer1 interrupt (context_switch.S) with the stack pointer
 * of the interrupted process. Returns the stack pointer to resume.
 */
uint8_t *ContextSwitch_SelectNextStack(uint8_t *current_sp);

#endif