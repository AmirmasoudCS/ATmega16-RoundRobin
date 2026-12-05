#include <avr/io.h>
#include <util/delay.h>

void Task2_Run(void)
{
    while (1)
    {
        PORTA ^= (1 << PA1);
        _delay_ms(400);
    }
}