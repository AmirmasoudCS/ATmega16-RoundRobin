#ifndef QUEUE_H
#define QUEUE_H

#include <stdint.h>
#include "process.h"

#define QUEUE_CAPACITY PROCESS_MAX_COUNT

typedef struct
{
    ProcessControlBlock *items[QUEUE_CAPACITY];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} ProcessQueue;

void Queue_Init(ProcessQueue *queue);
uint8_t Queue_Enqueue(ProcessQueue *queue, ProcessControlBlock *process);
ProcessControlBlock *Queue_Dequeue(ProcessQueue *queue);
uint8_t Queue_IsEmpty(const ProcessQueue *queue);

#endif