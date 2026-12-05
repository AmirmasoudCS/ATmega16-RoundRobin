#ifndef PROCESS_H
#define PROCESS_H

#include <stdint.h>

/* Three application tasks plus the idle task. */
#define PROCESS_MAX_COUNT 4

/* Stacks are pre-filled with this value to measure how deep they get used. */
#define STACK_CANARY 0xA5

#define PROCESS_UNUSED  0
#define PROCESS_READY   1
#define PROCESS_RUNNING 2
#define PROCESS_BLOCKED 3

typedef void (*ProcessEntry)(void);

typedef struct
{
    uint8_t *saved_sp;          /* stack pointer while not running      */
    uint8_t *stack_base;        /* lowest address of the stack          */
    uint16_t stack_size;
    uint32_t wakeup_tick;       /* used while BLOCKED                   */
    volatile uint8_t state;
    uint8_t pid;                /* 1..PROCESS_MAX_COUNT                 */
} ProcessControlBlock;

void Process_Init(void);

/*
 * Create a process that uses the given stack buffer. The stack is filled
 * with a canary and the initial register frame is built on it.
 * Returns NULL when no slot is free or the arguments are invalid.
 */
ProcessControlBlock *Process_Create(ProcessEntry entry,
                                    uint8_t *stack,
                                    uint16_t stack_size);

ProcessControlBlock *Process_GetByIndex(uint8_t index);

/* Number of stack bytes used so far (high-water mark). */
uint16_t Process_StackUsed(const ProcessControlBlock *process);

#endif