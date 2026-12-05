
#ifndef QUEUE_H
#define QUEUE_H

#include <stdint.h>
#include "process.h"

#define QUEUE_CAPACITY PROCESS_MAX_COUNT

typedef struct
{
    ProcessControlBlock *items[QUEUE_CAPACITY];
    uint8_t front;
    uint8_t rear;
    uint8_t count;
} ProcessQueue;

void Queue_Init(ProcessQueue *queue);
uint8_t Queue_Enqueue(ProcessQueue *queue, ProcessControlBlock *process);
ProcessControlBlock *Queue_Dequeue(ProcessQueue *queue);
ProcessControlBlock *Queue_Peek(const ProcessQueue *queue);
uint8_t Queue_IsEmpty(const ProcessQueue *queue);
uint8_t Queue_IsFull(const ProcessQueue *queue);
uint8_t Queue_Size(const ProcessQueue *queue);

#endif
