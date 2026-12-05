
#include "queue.h"
#include <stddef.h>

void Queue_Init(ProcessQueue *queue)
{
    if (queue == NULL)
        return;

    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;

    for (uint8_t i = 0; i < QUEUE_CAPACITY; i++)
        queue->items[i] = NULL;
}

uint8_t Queue_Enqueue(ProcessQueue *queue, ProcessControlBlock *process)
{
    if (queue == NULL || process == NULL || Queue_IsFull(queue))
        return 0;

    queue->items[queue->rear] = process;
    queue->rear = (queue->rear + 1) % QUEUE_CAPACITY;
    queue->count++;

    return 1;
}

ProcessControlBlock *Queue_Dequeue(ProcessQueue *queue)
{
    if (Queue_IsEmpty(queue))
        return NULL;

    ProcessControlBlock *process = queue->items[queue->front];

    queue->items[queue->front] = NULL;
    queue->front = (queue->front + 1) % QUEUE_CAPACITY;
    queue->count--;

    return process;
}

ProcessControlBlock *Queue_Peek(const ProcessQueue *queue)
{
    if (Queue_IsEmpty(queue))
        return NULL;

    return queue->items[queue->front];
}

uint8_t Queue_IsEmpty(const ProcessQueue *queue)
{
    return (queue == NULL || queue->count == 0);
}

uint8_t Queue_IsFull(const ProcessQueue *queue)
{
    return (queue != NULL && queue->count >= QUEUE_CAPACITY);
}

uint8_t Queue_Size(const ProcessQueue *queue)
{
    return (queue == NULL) ? 0 : queue->count;
}
