
#include "lcd.h"

#include <stdint.h>
#include <stddef.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

static void LCD_PrintNumber(uint32_t number, uint8_t digits)
{
    char buffer[10];

    for (int8_t i = digits - 1; i >= 0; i--)
    {
        buffer[i] = '0' + (number % 10);
        number /= 10;
    }

    for (uint8_t i = 0; i < digits; i++)
    {
        LCD_Data(buffer[i]);
    }
}

void LCD_ShowStats(const SchedulerStats *stats, uint8_t page, uint8_t current_pid)
{
    if (stats == NULL)
        return;

    uint8_t previous_sreg = SREG;
    cli();

    if (page == 0)
    {
        LCD_Command(0x80);
        LCD_Print("ROUND ROBIN OS ");

        LCD_Command(0xC0);
        LCD_Print("CURRENT PID: ");

        uint8_t pid = 0;

        /* The caller can supply the current PID separately later. */
        LCD_Data('0' + current_pid);
    }
    else if (page == 1)
    {
        LCD_Command(0x80);
        LCD_Print("SCHEDULER STATS");

        LCD_Command(0xC0);
        LCD_Print("TICKS:");
        LCD_PrintNumber(stats->total_ticks, 6);
    }
    else if (page == 2)
    {
        LCD_Command(0x80);
        LCD_Print("CONTEXT SWITCH");

        LCD_Command(0xC0);
        LCD_Print("COUNT:");
        LCD_PrintNumber(stats->context_switches, 6);
    }
    else if (page == 3)
    {
        LCD_Command(0x80);
        LCD_Print("TASK EXEC TICKS");

        LCD_Command(0xC0);
        LCD_Print("1:");
        LCD_PrintNumber(stats->task_ticks[0], 4);
        LCD_Print(" 2:");
        LCD_PrintNumber(stats->task_ticks[1], 4);
    }
    else if (page == 4)
    {
        LCD_Command(0x80);
        LCD_Print("TASK 3 EXEC TICKS");

        LCD_Command(0xC0);
        LCD_Print("P3:");
        LCD_PrintNumber(stats->task_ticks[2], 6);
    }

    SREG = previous_sreg;
}
