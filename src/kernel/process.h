
#ifndef PROCESS_H
#define PROCESS_H

#include <stdint.h>

#define PROCESS_MAX_COUNT 4
#define PROCESS_STACK_SIZE 128

typedef void (*ProcessEntry)(void);

typedef enum
{
    PROCESS_UNUSED,
    PROCESS_NEW,
    PROCESS_READY,
    PROCESS_RUNNING,
    PROCESS_BLOCKED,
    PROCESS_TERMINATED
} ProcessState;

typedef struct
{
    uint8_t pid;
    ProcessEntry entry;
    uint8_t *saved_sp;
    uint8_t *stack_base;
    uint16_t stack_size;
    uint8_t priority;

    volatile ProcessState state;
    uint32_t wakeup_tick;

} ProcessControlBlock;

void Process_Init(void);

ProcessControlBlock *Process_Create(
    ProcessEntry entry,
    uint8_t priority
);

ProcessControlBlock *Process_GetByIndex(uint8_t index);
ProcessControlBlock *Process_GetCurrent(void);
void Process_SetCurrent(ProcessControlBlock *process);
uint8_t Process_GetCount(void);

#endif
