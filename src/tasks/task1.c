#include <avr/io.h>
#include <util/delay.h>

void Task1_Run(void)
{
    while (1)
    {
        PORTA ^= (1 << PA0);
        _delay_ms(250);
    }
}