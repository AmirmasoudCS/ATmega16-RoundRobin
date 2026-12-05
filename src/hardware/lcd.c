
#include "lcd.h"

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#define LCD_RS PB0
#define LCD_E  PB1

#define LCD_DATA_MASK 0x3C

static uint8_t displayed_pid = 0xFF;

static void LCD_PulseEnable(void)
{
    PORTB |= (1 << LCD_E);
    _delay_us(1);
    PORTB &= ~(1 << LCD_E);
    _delay_us(50);
}

static void LCD_SendNibble(uint8_t nibble)
{
    PORTB = (PORTB & ~LCD_DATA_MASK) |
            ((nibble & 0x0F) << 2);

    LCD_PulseEnable();
}

static void LCD_Command(uint8_t command)
{
    PORTB &= ~(1 << LCD_RS);

    LCD_SendNibble(command >> 4);
    LCD_SendNibble(command);

    if (command == 0x01 || command == 0x02)
        _delay_ms(2);
}

static void LCD_Data(uint8_t data)
{
    PORTB |= (1 << LCD_RS);

    LCD_SendNibble(data >> 4);
    LCD_SendNibble(data);
}

static void LCD_Print(const char *text)
{
    while (*text)
    {
        LCD_Data(*text++);
    }
}

void LCD_Init(void)
{
    /* Configure PB0-PB5 as outputs. */
    DDRB |= 0x3F;

    PORTB &= ~0x3F;

    _delay_ms(40);

    /* Initialize the LCD in 4-bit mode. */
    PORTB &= ~(1 << LCD_RS);

    LCD_SendNibble(0x03);
    _delay_ms(5);

    LCD_SendNibble(0x03);
    _delay_us(150);

    LCD_SendNibble(0x03);
    _delay_us(150);

    LCD_SendNibble(0x02);

    /* 4-bit mode, 2 lines, 5x8 font. */
    LCD_Command(0x28);

    /* Display on, cursor off. */
    LCD_Command(0x0C);

    /* Increment cursor after each character. */
    LCD_Command(0x06);

    /* Clear display. */
    LCD_Command(0x01);

    LCD_Print("ROUND ROBIN OS");
    LCD_Command(0xC0);
    LCD_Print("CURRENT PID: -");
}

void LCD_ShowPID(uint8_t pid)
{
    if (pid == displayed_pid)
        return;

    /* Prevent task switching during an LCD transaction. */
    uint8_t previous_sreg = SREG;
    cli();

    if (pid != displayed_pid)
    {
        LCD_Command(0xC0);
        LCD_Print("CURRENT PID: ");

        LCD_Data('0' + pid);

        displayed_pid = pid;
    }

    /* Restore the previous interrupt state. */
    SREG = previous_sreg;
}
