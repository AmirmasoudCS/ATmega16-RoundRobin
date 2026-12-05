
#include "lcd.h"

#include <stdint.h>
#include <stddef.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#define LCD_RS PB0
#define LCD_E  PB1

#define LCD_DATA_MASK 0x3C

static uint8_t displayed_pid = 0xFF;

/* Send an enable pulse to the LCD. */
static void LCD_PulseEnable(void)
{
    PORTB |= (1 << LCD_E);
    _delay_us(1);

    PORTB &= ~(1 << LCD_E);
    _delay_us(50);
}

/* Send four data bits to the LCD. */
static void LCD_SendNibble(uint8_t nibble)
{
    PORTB = (PORTB & ~LCD_DATA_MASK) |
            ((nibble & 0x0F) << 2);

    LCD_PulseEnable();
}

/* Send an instruction to the LCD. */
static void LCD_Command(uint8_t command)
{
    PORTB &= ~(1 << LCD_RS);

    LCD_SendNibble(command >> 4);
    LCD_SendNibble(command);

    if (command == 0x01 || command == 0x02)
        _delay_ms(2);
}

/* Send one character to the LCD. */
static void LCD_Data(uint8_t data)
{
    PORTB |= (1 << LCD_RS);

    LCD_SendNibble(data >> 4);
    LCD_SendNibble(data);
}

/* Print a string on the LCD. */
static void LCD_Print(const char *text)
{
    while (*text)
    {
        LCD_Data(*text++);
    }
}

/* Print a number using a fixed number of digits. */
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

/* Initialize the LCD in 4-bit mode. */
void LCD_Init(void)
{
    DDRB |= 0x3F;
    PORTB &= ~0x3F;

    _delay_ms(40);

    PORTB &= ~(1 << LCD_RS);

    LCD_SendNibble(0x03);
    _delay_ms(5);

    LCD_SendNibble(0x03);
    _delay_us(150);

    LCD_SendNibble(0x03);
    _delay_us(150);

    LCD_SendNibble(0x02);

    LCD_Command(0x28);
    LCD_Command(0x0C);
    LCD_Command(0x06);
    LCD_Command(0x01);

    LCD_Print("ROUND ROBIN OS");
    LCD_Command(0xC0);
    LCD_Print("CURRENT PID: -");
}

/* Display the current process PID. */
void LCD_ShowPID(uint8_t pid)
{
    if (pid == displayed_pid)
        return;

    uint8_t previous_sreg = SREG;
    cli();

    if (pid != displayed_pid)
    {
        LCD_Command(0xCD);
        LCD_Data('0' + pid);

        displayed_pid = pid;
    }

    SREG = previous_sreg;
}

/* Display scheduler statistics. */
void LCD_ShowStats(const SchedulerStats *stats,
                   uint8_t page,
                   uint8_t current_pid)
{
    if (stats == NULL)
        return;

    uint8_t previous_sreg = SREG;
    cli();

    LCD_Command(0x01);

    if (page == 0)
    {
        LCD_Print("ROUND ROBIN OS");

        LCD_Command(0xC0);
        LCD_Print("CURRENT PID: ");
        LCD_Data('0' + current_pid);
    }
    else if (page == 1)
    {
        LCD_Print("SCHEDULER STATS");

        LCD_Command(0xC0);
        LCD_Print("TICKS:");
        LCD_PrintNumber(stats->total_ticks, 6);
    }
    else if (page == 2)
    {
        LCD_Print("CONTEXT SWITCH");

        LCD_Command(0xC0);
        LCD_Print("COUNT:");
        LCD_PrintNumber(stats->context_switches, 6);
    }
    else if (page == 3)
    {
        LCD_Print("TASK EXEC TICKS");

        LCD_Command(0xC0);
        LCD_Print("P1:");
        LCD_PrintNumber(stats->task_ticks[0], 4);
        LCD_Print(" P2:");
        LCD_PrintNumber(stats->task_ticks[1], 4);
    }
    else if (page == 4)
    {
        LCD_Print("TASK 3 TICKS");

        LCD_Command(0xC0);
        LCD_Print("P3:");
        LCD_PrintNumber(stats->task_ticks[2], 6);
    }

    SREG = previous_sreg;
}
