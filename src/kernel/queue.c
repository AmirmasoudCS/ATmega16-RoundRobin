#include "queue.h"

#include <stddef.h>

void Queue_Init(ProcessQueue *queue)
{
    queue->head = 0;
    queue->tail = 0;
    queue->count = 0;

    for (uint8_t i = 0; i < QUEUE_CAPACITY; i++)
        queue->items[i] = NULL;
}

uint8_t Queue_Enqueue(ProcessQueue *queue, ProcessControlBlock *process)
{
    if (process == NULL || queue->count >= QUEUE_CAPACITY)
        return 0;

    queue->items[queue->tail] = process;
    queue->tail++;
    if (queue->tail >= QUEUE_CAPACITY)
        queue->tail = 0;

    queue->count++;
    return 1;
}

ProcessControlBlock *Queue_Dequeue(ProcessQueue *queue)
{
    if (queue->count == 0)
        return NULL;

    ProcessControlBlock *process = queue->items[queue->head];
    queue->items[queue->head] = NULL;

    queue->head++;
    if (queue->head >= QUEUE_CAPACITY)
        queue->head = 0;

    queue->count--;
    return process;
}

uint8_t Queue_IsEmpty(const ProcessQueue *queue)
{
    return (queue->count == 0);
}