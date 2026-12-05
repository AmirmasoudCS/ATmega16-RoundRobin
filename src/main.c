#include <stdint.h>
#include <stddef.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>

#include "kernel/process.h"
#include "kernel/scheduler.h"
#include "kernel/scheduler_stats.h"
#include "policies/round_robin.h"
#include "hardware/lcd.h"
#include "hardware/display_manager.h"

#define TASK_STACK_SIZE 128
#define IDLE_STACK_SIZE 200

void Task1_Run(void);
void Task2_Run(void);
void Task3_Run(void);

static uint8_t task_stacks[3][TASK_STACK_SIZE];
static uint8_t idle_stack[IDLE_STACK_SIZE];

/* Runs whenever no task is ready. It is the only code that touches the LCD. */
static void Idle_Run(void)
{
    while (1)
    {
        DisplayManager_Update();
    }
}

int main(void)
{
    cli();

    /* LEDs on PA0..PA2. */
    DDRA |= 0x07;
    PORTA &= (uint8_t)~0x07;

    Lcd_Init(&lcd_main);
    Lcd_SetCursor(&lcd_main, 0, 0);
    Lcd_PrintP(&lcd_main, PSTR("ROUND ROBIN OS  "));
    Lcd_SetCursor(&lcd_main, 1, 0);
    Lcd_PrintP(&lcd_main, PSTR("STARTING...     "));

    DisplayManager_Init();

    Process_Init();
    Scheduler_Init();
    SchedulerStats_Init();
    RoundRobin_Init();

    ProcessControlBlock *task1 = Process_Create(Task1_Run, task_stacks[0], TASK_STACK_SIZE);
    ProcessControlBlock *task2 = Process_Create(Task2_Run, task_stacks[1], TASK_STACK_SIZE);
    ProcessControlBlock *task3 = Process_Create(Task3_Run, task_stacks[2], TASK_STACK_SIZE);
    ProcessControlBlock *idle  = Process_Create(Idle_Run,  idle_stack,     IDLE_STACK_SIZE);

    if (task1 == NULL || task2 == NULL || task3 == NULL || idle == NULL)
    {
        while (1)
        {
        }
    }

    Scheduler_SetIdle(idle);

    if (!Scheduler_AddProcess(task1) ||
        !Scheduler_AddProcess(task2) ||
        !Scheduler_AddProcess(task3))
    {
        while (1)
        {
        }
    }

    /* Starts Timer1 and jumps into the first process. Never returns. */
    Scheduler_Start();
}