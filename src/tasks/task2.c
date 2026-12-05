#include <avr/io.h>
#include <util/delay.h>

#include "../hardware/display_manager.h"

void Task2_Run(void)
{
    while (1)
    {
        DisplayManager_Update();

        PORTA ^= (1 << PA1);

        _delay_ms(1500);
    }
}