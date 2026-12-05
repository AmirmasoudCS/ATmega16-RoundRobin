
#include "scheduler.h"
#include "queue.h"
#include <stddef.h>

static ProcessQueue ready_queue;

void Scheduler_Init(void)
{
    Queue_Init(&ready_queue);
    Process_SetCurrent(NULL);
}

uint8_t Scheduler_AddProcess(ProcessControlBlock *process)
{
    if (process == NULL || process->state != PROCESS_NEW)
        return 0;

    if (!Queue_Enqueue(&ready_queue, process))
        return 0;

    process->state = PROCESS_READY;

    return 1;
}

ProcessControlBlock *Scheduler_SelectNext(void)
{
    ProcessControlBlock *next_process = Queue_Dequeue(&ready_queue);

    if (next_process == NULL)
        return NULL;

    next_process->state = PROCESS_RUNNING;
    Process_SetCurrent(next_process);

    return next_process;
}

ProcessControlBlock *Scheduler_GetCurrent(void)
{
    return Process_GetCurrent();
}

void Scheduler_SetCurrent(ProcessControlBlock *process)
{
    Process_SetCurrent(process);
}
