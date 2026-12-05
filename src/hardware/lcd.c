
#include "lcd.h"

#include <stdint.h>
#include <stddef.h>
#include <avr/io.h>
#include <util/delay.h>

#define LCD_RS PB0
#define LCD_E  PB1

#define LCD_DATA_MASK 0x3C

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

    for (uint8_t i = digits; i > 0; i--)
    {
        buffer[i - 1] = '0' + (number % 10);
        number /= 10;
    }

    for (uint8_t i = 0; i < digits; i++)
    {
        LCD_Data(buffer[i]);
    }
}

/* Position the cursor at a specific LCD location. */
static void LCD_SetCursor(uint8_t row, uint8_t column)
{
    uint8_t address = (row == 0) ? 0x00 : 0x40;
    LCD_Command(0x80 | (address + column));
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

    LCD_Command(0x28);  // 4-bit, 2 lines, 5x8 font
    LCD_Command(0x0C);  // Display on, cursor off
    LCD_Command(0x06);  // Increment cursor
    LCD_Command(0x01);  // Clear display

    LCD_SetCursor(0, 0);
    LCD_Print("ROUND ROBIN OS");

    LCD_SetCursor(1, 0);
    LCD_Print("INITIALIZING...");
}

/* Display one of the four information pages. */
void LCD_ShowPage(
    uint8_t page,
    const SchedulerStats *stats,
    uint8_t current_pid
)
{
    if (stats == NULL)
        return;

    /* Page 0: Current process */
    if (page == 0)
    {
        LCD_SetCursor(0, 0);
        LCD_Print("CURRENT PROCESS ");

        LCD_SetCursor(1, 0);
        LCD_Print("PID: ");

        if (current_pid >= 1 && current_pid <= PROCESS_MAX_COUNT)
            LCD_Data('0' + current_pid);
        else
            LCD_Data('-');

        LCD_Print("              ");
    }

    /* Page 1: Per-process allocated ticks */
    else if (page == 1)
    {
        LCD_SetCursor(0, 0);
        LCD_Print("P1:");
        LCD_PrintNumber(stats->task_ticks[0] % 10000, 4);
        LCD_Print(" P2:");
        LCD_PrintNumber(stats->task_ticks[1] % 10000, 4);

        LCD_SetCursor(1, 0);
        LCD_Print("P3:");
        LCD_PrintNumber(stats->task_ticks[2] % 10000, 4);
        LCD_Print("            ");
    }

    /* Page 2: Overall scheduler statistics */
    else if (page == 2)
    {
        LCD_SetCursor(0, 0);
        LCD_Print("SCHEDULER STATS ");

        LCD_SetCursor(1, 0);
        LCD_Print("Ticks:");
        LCD_PrintNumber(stats->total_ticks % 10000, 4);

        LCD_Print(" SW:");
        LCD_PrintNumber(stats->context_switches % 1000, 3);
    }

    /* Page 3: Scheduling configuration */
    else if (page == 3)
    {
        LCD_SetCursor(0, 0);
        LCD_Print("CONFIGURATION   ");

        LCD_SetCursor(1, 0);
        LCD_Print("ROUND ROBIN Q:10");
    }
}
