
#ifndef CONTEXT_SWITCH_H
#define CONTEXT_SWITCH_H

#include <stdint.h>
#include "../kernel/process.h"

/*
 * Saves the current process context and restores
 * the context of the next process.
 *
 * The actual implementation is written in AVR assembly.
 */
void ContextSwitch(ProcessControlBlock *next_process);

#endif
