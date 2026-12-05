#include <stdint.h>
#include <stddef.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <util/delay.h>

#include "kernel/process.h"
#include "kernel/scheduler.h"
#include "kernel/scheduler_stats.h"
#include "policies/round_robin.h"
#include "hardware/lcd.h"
#include "hardware/display_manager.h"

/*
 * Test mode (for finding problems):
 *   0 = normal firmware
 *   1 = LCD + buttons only, no scheduler, no interrupts (hardware check)
 *   2 = scheduler and LEDs, idle task does nothing (kernel check)
 *   3 = normal firmware but button interrupts switched off
 *   4 = normal firmware, but always shows crash information for 2.5 s first:
 *       B = number of starts, F = reset flags (hex), P = last process,
 *       T = last tick, S = last stack pointer (all from before the restart)
 *   5 = like normal firmware (no delay). Only after a restart it shows the
 *       crash information and the stack usage from before the restart.
 */
#define BOOT_MODE 5

#define TASK_STACK_SIZE 128
#define IDLE_STACK_SIZE 200

void Task1_Run(void);
void Task2_Run(void);
void Task3_Run(void);

#if BOOT_MODE == 4 || BOOT_MODE == 5
/* .noinit: not cleared at startup, so the values survive a restart. */
static uint16_t boot_magic __attribute__((section(".noinit")));
static uint16_t boot_count __attribute__((section(".noinit")));

static uint8_t task_stacks[3][TASK_STACK_SIZE] __attribute__((section(".noinit")));
static uint8_t idle_stack[IDLE_STACK_SIZE] __attribute__((section(".noinit")));
#else
static uint8_t task_stacks[3][TASK_STACK_SIZE];
static uint8_t idle_stack[IDLE_STACK_SIZE];
#endif

#if BOOT_MODE == 4 || BOOT_MODE == 5
/* Bytes used in a stack before the restart (counts the untouched canary). */
static uint16_t OldStackUsed(const uint8_t *stack, uint16_t size)
{
    uint16_t untouched = 0;

    while (untouched < size && stack[untouched] == STACK_CANARY)
        untouched++;

    return (uint16_t)(size - untouched);
}

static void PrintHexByte(uint8_t value)
{
    Lcd_PrintChar(&lcd_main, (char)("0123456789ABCDEF"[value >> 4]));
    Lcd_PrintChar(&lcd_main, (char)("0123456789ABCDEF"[value & 0x0F]));
}

static void ShowCrashInfo(uint8_t reset_flags)
{
    Lcd_SetCursor(&lcd_main, 0, 0);
    Lcd_PrintP(&lcd_main, PSTR("B:"));
    Lcd_PrintNumber(&lcd_main, boot_count, 4);
    Lcd_PrintP(&lcd_main, PSTR(" F:"));
    PrintHexByte(reset_flags);
    Lcd_PrintP(&lcd_main, PSTR(" P:"));
    Lcd_PrintNumber(&lcd_main, debug_last_pid, 1);
    Lcd_PrintP(&lcd_main, PSTR(" "));

    Lcd_SetCursor(&lcd_main, 1, 0);
    Lcd_PrintP(&lcd_main, PSTR("T:"));
    Lcd_PrintNumber(&lcd_main, debug_last_tick, 5);
    Lcd_PrintP(&lcd_main, PSTR(" S:"));
    Lcd_PrintNumber(&lcd_main, debug_last_sp, 4);
    Lcd_PrintP(&lcd_main, PSTR("  "));
}

static void ShowStackInfo(void)
{
    Lcd_SetCursor(&lcd_main, 0, 0);
    Lcd_PrintP(&lcd_main, PSTR("U1:"));
    Lcd_PrintNumber(&lcd_main, OldStackUsed(task_stacks[0], TASK_STACK_SIZE), 3);
    Lcd_PrintP(&lcd_main, PSTR(" U2:"));
    Lcd_PrintNumber(&lcd_main, OldStackUsed(task_stacks[1], TASK_STACK_SIZE), 3);
    Lcd_PrintP(&lcd_main, PSTR("  "));

    Lcd_SetCursor(&lcd_main, 1, 0);
    Lcd_PrintP(&lcd_main, PSTR("U3:"));
    Lcd_PrintNumber(&lcd_main, OldStackUsed(task_stacks[2], TASK_STACK_SIZE), 3);
    Lcd_PrintP(&lcd_main, PSTR(" U4:"));
    Lcd_PrintNumber(&lcd_main, OldStackUsed(idle_stack, IDLE_STACK_SIZE), 3);
    Lcd_PrintP(&lcd_main, PSTR("  "));
}
#endif

#if BOOT_MODE == 1
/* Polls the buttons and shows their live pin state. No interrupts at all. */
static void LcdOnlyTest(void)
{
    uint8_t page = 0;
    uint16_t counter = 0;
    uint8_t last_next = 1;
    uint8_t last_previous = 1;

    DDRD &= (uint8_t)~((1 << PD2) | (1 << PD3));
    PORTD |= (uint8_t)((1 << PD2) | (1 << PD3));

    while (1)
    {
        uint8_t next = (uint8_t)((PIND >> PD2) & 1);
        uint8_t previous = (uint8_t)((PIND >> PD3) & 1);

        if (last_next && !next)
            page = (uint8_t)((page + 1) % 4);

        if (last_previous && !previous)
            page = (uint8_t)((page + 3) % 4);

        last_next = next;
        last_previous = previous;

        Lcd_SetCursor(&lcd_main, 0, 0);
        Lcd_PrintP(&lcd_main, PSTR("LCD TEST PAGE "));
        Lcd_PrintChar(&lcd_main, (char)('1' + page));
        Lcd_PrintChar(&lcd_main, ' ');

        Lcd_SetCursor(&lcd_main, 1, 0);
        Lcd_PrintP(&lcd_main, PSTR("N:"));
        Lcd_PrintChar(&lcd_main, (char)('0' + next));
        Lcd_PrintP(&lcd_main, PSTR(" P:"));
        Lcd_PrintChar(&lcd_main, (char)('0' + previous));
        Lcd_PrintP(&lcd_main, PSTR(" C:"));
        Lcd_PrintNumber(&lcd_main, counter, 4);
        Lcd_PrintP(&lcd_main, PSTR("  "));

        counter++;
        _delay_ms(20);
    }
}
#endif

/* Runs whenever no task is ready. It is the only code that touches the LCD. */
static void Idle_Run(void)
{
    while (1)
    {
#if BOOT_MODE != 2
        DisplayManager_Update();
#endif
    }
}

int main(void)
{
    cli();

    /* LEDs on PA0..PA2. */
    DDRA |= 0x07;
    PORTA &= (uint8_t)~0x07;

    Lcd_Init(&lcd_main);

#if BOOT_MODE == 4 || BOOT_MODE == 5
    {
        uint8_t reset_flags = MCUCSR;
        MCUCSR = 0;

        if (boot_magic != 0xA55A)
        {
            boot_magic = 0xA55A;
            boot_count = 0;
        }

        boot_count++;

#if BOOT_MODE == 4
        ShowCrashInfo(reset_flags);
        _delay_ms(2500);
#else
        if (boot_count > 1)
        {
            ShowCrashInfo(reset_flags);
            _delay_ms(4000);
            ShowStackInfo();
            _delay_ms(4000);
        }
#endif
    }
#endif

#if BOOT_MODE == 1
    LcdOnlyTest();
#endif

    DisplayManager_Init();

#if BOOT_MODE == 3
    GICR &= (uint8_t)~((1 << INT0) | (1 << INT1));
#endif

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