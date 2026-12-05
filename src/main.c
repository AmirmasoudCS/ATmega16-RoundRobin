
#define F_CPU 8000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <stddef.h>

#include "kernel/process.h"
#include "kernel/scheduler.h"
#include "kernel/scheduler_stats.h"

#include "hardware/timer.h"
#include "hardware/context_switch.h"
#include "hardware/lcd.h"
#include "hardware/display_manager.h"

#include "policies/round_robin.h"

void Task1_Run(void);
void Task2_Run(void);
void Task3_Run(void);

/* The idle task runs whenever application tasks are blocked. */
void Idle_Run(void)
{
    while (1)
    {
        DisplayManager_Update();
    }
}

int main(void)
{
    cli();

    DDRA = 0x07;
    PORTA = 0x00;

    LCD_Init();
    DisplayManager_Init();

    Process_Init();
    Scheduler_Init();
    SchedulerStats_Init();
    RoundRobin_Init();

    ProcessControlBlock *task1 = Process_Create(Task1_Run, 1);
    ProcessControlBlock *task2 = Process_Create(Task2_Run, 1);
    ProcessControlBlock *task3 = Process_Create(Task3_Run, 1);
    ProcessControlBlock *idle = Process_Create(Idle_Run, 0);

    if (task1 == NULL || task2 == NULL ||
        task3 == NULL || idle == NULL)
    {
        while (1) {}
    }

    if (!Scheduler_AddProcess(task1) ||
        !Scheduler_AddProcess(task2) ||
        !Scheduler_AddProcess(task3) ||
        !Scheduler_AddProcess(idle))
    {
        while (1) {}
    }

    ProcessControlBlock *first = Scheduler_SelectNext();

    if (first == NULL)
    {
        while (1) {}
    }

    Timer_Init();
    Timer_Start();

    ContextSwitch_Start(first->saved_sp);

    return 0;
}