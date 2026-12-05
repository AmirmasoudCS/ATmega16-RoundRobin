#ifndef LCD_H
#define LCD_H

#include <stdint.h>

/*
 * Description of one HD44780 16x2 LCD wired in 4-bit mode.
 * RS and E can be any pins of the port; D4..D7 must be four consecutive
 * pins starting at data_shift. RW must be tied to ground.
 * To add a second LCD, define another Lcd constant and pass it to the
 * functions below.
 */
typedef struct
{
    volatile uint8_t *port;
    volatile uint8_t *ddr;
    uint8_t rs_pin;
    uint8_t e_pin;
    uint8_t data_shift;
} Lcd;

/* Main LCD: RS=PB0, E=PB1, D4..D7=PB2..PB5. */
extern const Lcd lcd_main;

void Lcd_Init(const Lcd *lcd);
void Lcd_SetCursor(const Lcd *lcd, uint8_t row, uint8_t column);
void Lcd_PrintChar(const Lcd *lcd, char c);

/* Print a string stored in flash, e.g. Lcd_PrintP(&lcd_main, PSTR("Hi")). */
void Lcd_PrintP(const Lcd *lcd, const char *text_in_flash);

/* Print an unsigned number with a fixed width (leading zeros, max 10). */
void Lcd_PrintNumber(const Lcd *lcd, uint32_t value, uint8_t digits);

#endif
