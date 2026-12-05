
#include <avr/io.h>
#include <util/delay.h>

#include "../hardware/display_manager.h"

void Task1_Run(void)
{
    while (1)
    {
        DisplayManager_Update();

        PORTA ^= (1 << PA0);

        _delay_ms(250);
    }
}
