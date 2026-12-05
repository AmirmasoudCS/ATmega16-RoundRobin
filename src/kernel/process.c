
#include "process.h"

#include <stddef.h>
#include <avr/interrupt.h>

/* Statically allocated process stacks */
static uint8_t process_stacks[PROCESS_MAX_COUNT][PROCESS_STACK_SIZE];

/* Process Control Blocks */
static ProcessControlBlock processes[PROCESS_MAX_COUNT];

/* Number of currently created processes */
static uint8_t process_count = 0;

/* Currently executing process */
static ProcessControlBlock *current_process = NULL;


/*
 * Called if a task function unexpectedly returns.
 * Task functions should normally run indefinitely.
 */
static void Process_Exit(void)
{
    cli();

    while (1)
    {
        // A returned task must not continue executing.
    }
}


/*
 * Initialize the process management module.
 */
void Process_Init(void)
{
    process_count = 0;
    current_process = NULL;

    for (uint8_t i = 0; i < PROCESS_MAX_COUNT; i++)
    {
        processes[i].pid = 0;
        processes[i].entry = NULL;
        processes[i].saved_sp = NULL;

        processes[i].stack_base = process_stacks[i];
        processes[i].stack_size = PROCESS_STACK_SIZE;

        processes[i].priority = 0;
        processes[i].state = PROCESS_UNUSED;
    }
}


/*
 * Initialize the stack of a newly created process.
 *
 * The stack layout must match the register restore
 * sequence implemented in context_switch.S.
 */
static void Process_InitStack(ProcessControlBlock *process)
{
    uint8_t *sp = process->stack_base + process->stack_size;

    uint16_t entry_address = (uint16_t)process->entry;
    uint16_t exit_address = (uint16_t)Process_Exit;

    /*
     * Stack grows downward.
     *
     * First, prepare a return address for the task.
     * If the task returns, execution enters Process_Exit.
     */
    *--sp = (uint8_t)(exit_address & 0xFF);
    *--sp = (uint8_t)(exit_address >> 8);

    /*
     * Simulate the return address pushed by interrupt entry.
     * RETI will eventually jump to the task entry function.
     */
    *--sp = (uint8_t)(entry_address & 0xFF);
    *--sp = (uint8_t)(entry_address >> 8);

    /*
     * Save area for CPU registers and SREG.
     *
     * Expected restore order:
     * r31 ... r2, r1, SREG, r0, RETI
     */

    *--sp = 0;  // r0
    *--sp = 0;  // SREG
    *--sp = 0;  // r1

    for (uint8_t reg = 2; reg <= 31; reg++)
    {
        *--sp = 0;
    }

    process->saved_sp = sp;
}


/*
 * Create a new process.
 */
ProcessControlBlock *Process_Create(
    ProcessEntry entry,
    uint8_t priority
)
{
    if (entry == NULL)
    {
        return NULL;
    }

    if (process_count >= PROCESS_MAX_COUNT)
    {
        return NULL;
    }

    for (uint8_t i = 0; i < PROCESS_MAX_COUNT; i++)
    {
        if (processes[i].state == PROCESS_UNUSED)
        {
            processes[i].pid = i + 1;

            processes[i].entry = entry;

            processes[i].priority = priority;

            processes[i].state = PROCESS_NEW;

            Process_InitStack(&processes[i]);

            process_count++;

            return &processes[i];
        }
    }

    return NULL;
}


/*
 * Get a process using its array index.
 */
ProcessControlBlock *Process_GetByIndex(uint8_t index)
{
    if (index >= PROCESS_MAX_COUNT)
    {
        return NULL;
    }

    if (processes[index].state == PROCESS_UNUSED)
    {
        return NULL;
    }

    return &processes[index];
}


/*
 * Get the currently executing process.
 */
ProcessControlBlock *Process_GetCurrent(void)
{
    return current_process;
}


/*
 * Update the currently executing process.
 */
void Process_SetCurrent(ProcessControlBlock *process)
{
    current_process = process;
}


/*
 * Return the number of created processes.
 */
uint8_t Process_GetCount(void)
{
    return process_count;
}
