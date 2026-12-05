#include "lcd.h"

#include <avr/io.h>
#include <avr/pgmspace.h>
#include <util/delay.h>

const Lcd lcd_main =
{
    &PORTB,
    &DDRB,
    PB0,    /* RS */
    PB1,    /* E  */
    2       /* D4..D7 = PB2..PB5 */
};

static uint8_t Lcd_DataMask(const Lcd *lcd)
{
    return (uint8_t)(0x0F << lcd->data_shift);
}

static void Lcd_PulseEnable(const Lcd *lcd)
{
    *lcd->port |= (uint8_t)(1 << lcd->e_pin);
    _delay_us(2);
    *lcd->port &= (uint8_t)~(1 << lcd->e_pin);
    _delay_us(50);
}

static void Lcd_SendNibble(const Lcd *lcd, uint8_t nibble)
{
    uint8_t value = *lcd->port;

    value &= (uint8_t)~Lcd_DataMask(lcd);
    value |= (uint8_t)((nibble & 0x0F) << lcd->data_shift);

    *lcd->port = value;
    Lcd_PulseEnable(lcd);
}

static void Lcd_SendByte(const Lcd *lcd, uint8_t value, uint8_t is_data)
{
    if (is_data)
        *lcd->port |= (uint8_t)(1 << lcd->rs_pin);
    else
        *lcd->port &= (uint8_t)~(1 << lcd->rs_pin);

    Lcd_SendNibble(lcd, (uint8_t)(value >> 4));
    Lcd_SendNibble(lcd, value);
}

static void Lcd_Command(const Lcd *lcd, uint8_t command)
{
    Lcd_SendByte(lcd, command, 0);

    if (command == 0x01 || command == 0x02)
        _delay_ms(2);
}

void Lcd_Init(const Lcd *lcd)
{
    uint8_t pins = (uint8_t)((1 << lcd->rs_pin) |
                             (1 << lcd->e_pin) |
                             Lcd_DataMask(lcd));

    *lcd->ddr |= pins;
    *lcd->port &= (uint8_t)~pins;

    _delay_ms(50);

    /* Standard HD44780 wake-up sequence for 4-bit mode. */
    Lcd_SendNibble(lcd, 0x03);
    _delay_ms(5);
    Lcd_SendNibble(lcd, 0x03);
    _delay_us(150);
    Lcd_SendNibble(lcd, 0x03);
    _delay_us(150);
    Lcd_SendNibble(lcd, 0x02);
    _delay_us(150);

    Lcd_Command(lcd, 0x28);     /* 4-bit, 2 lines, 5x8 font */
    Lcd_Command(lcd, 0x0C);     /* display on, cursor off   */
    Lcd_Command(lcd, 0x06);     /* increment cursor         */
    Lcd_Command(lcd, 0x01);     /* clear display            */
}

void Lcd_SetCursor(const Lcd *lcd, uint8_t row, uint8_t column)
{
    uint8_t address = (row == 0) ? 0x00 : 0x40;

    Lcd_Command(lcd, (uint8_t)(0x80 | (address + column)));
}

void Lcd_PrintChar(const Lcd *lcd, char c)
{
    Lcd_SendByte(lcd, (uint8_t)c, 1);
}

void Lcd_PrintP(const Lcd *lcd, const char *text_in_flash)
{
    char c;

    while ((c = (char)pgm_read_byte(text_in_flash++)) != '\0')
        Lcd_PrintChar(lcd, c);
}

void Lcd_PrintNumber(const Lcd *lcd, uint32_t value, uint8_t digits)
{
    /* No local array on purpose: keeps this function's stack frame tiny. */
    uint32_t divisor = 1;

    if (digits > 10)
        digits = 10;

    for (uint8_t i = 1; i < digits; i++)
        divisor *= 10;

    while (divisor > 0 && digits > 0)
    {
        Lcd_PrintChar(lcd, (char)('0' + (uint8_t)((value / divisor) % 10)));
        divisor /= 10;
        digits--;
    }
}