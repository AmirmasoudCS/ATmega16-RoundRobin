#include "process.h"

#include <stddef.h>
#include <avr/interrupt.h>

/*
 * Number of bytes pushed by the context switch code:
 * r0, SREG, r1..r31 = 33 bytes (see context_switch.S).
 */
#define CONTEXT_FRAME_BYTES 33

static ProcessControlBlock processes[PROCESS_MAX_COUNT];
static uint8_t process_count = 0;

/* A task must never return. If it does, stop here. */
static void Process_Exit(void)
{
    cli();

    while (1)
    {
    }
}

void Process_Init(void)
{
    process_count = 0;

    for (uint8_t i = 0; i < PROCESS_MAX_COUNT; i++)
    {
        processes[i].saved_sp = NULL;
        processes[i].stack_base = NULL;
        processes[i].stack_size = 0;
        processes[i].wakeup_tick = 0;
        processes[i].state = PROCESS_UNUSED;
        processes[i].pid = 0;
    }
}

ProcessControlBlock *Process_Create(ProcessEntry entry,
                                    uint8_t *stack,
                                    uint16_t stack_size)
{
    if (entry == NULL || stack == NULL || stack_size < 64)
        return NULL;

    if (process_count >= PROCESS_MAX_COUNT)
        return NULL;

    ProcessControlBlock *process = &processes[process_count];

    for (uint16_t i = 0; i < stack_size; i++)
        stack[i] = STACK_CANARY;

    uint8_t *sp = stack + stack_size - 1;

    uint16_t exit_address = (uint16_t)(uintptr_t)Process_Exit;
    uint16_t entry_address = (uint16_t)(uintptr_t)entry;

    /* Return address used if the task function returns (low byte first). */
    *sp-- = (uint8_t)(exit_address & 0xFF);
    *sp-- = (uint8_t)(exit_address >> 8);

    /* Program counter loaded by RETI when the task starts. */
    *sp-- = (uint8_t)(entry_address & 0xFF);
    *sp-- = (uint8_t)(entry_address >> 8);

    /* r0, SREG, r1 ... r31: all zero (r1 must be zero for avr-gcc). */
    for (uint8_t i = 0; i < CONTEXT_FRAME_BYTES; i++)
        *sp-- = 0;

    process->saved_sp = sp;
    process->stack_base = stack;
    process->stack_size = stack_size;
    process->wakeup_tick = 0;
    process->pid = (uint8_t)(process_count + 1);
    process->state = PROCESS_READY;

    process_count++;

    return process;
}

ProcessControlBlock *Process_GetByIndex(uint8_t index)
{
    if (index >= PROCESS_MAX_COUNT || processes[index].state == PROCESS_UNUSED)
        return NULL;

    return &processes[index];
}

uint16_t Process_StackUsed(const ProcessControlBlock *process)
{
    if (process == NULL || process->stack_base == NULL)
        return 0;

    uint16_t untouched = 0;

    while (untouched < process->stack_size &&
           process->stack_base[untouched] == STACK_CANARY)
    {
        untouched++;
    }

    return (uint16_t)(process->stack_size - untouched);
}