#include <avr/io.h>
#include <util/delay.h>

void Task3_Run(void)
{
    while (1)
    {
        PORTA ^= (1 << PA2);
        _delay_ms(600);
    }
}