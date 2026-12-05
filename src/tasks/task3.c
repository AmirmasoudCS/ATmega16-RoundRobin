
#include <avr/io.h>
#include <util/delay.h>
#include <stddef.h>

#include "../kernel/process.h"
#include "../hardware/lcd.h"

void Task3_Run(void)
{
    while (1)
    {
        ProcessControlBlock *current = Process_GetCurrent();

        if (current != NULL)
            LCD_ShowPID(current->pid);

        PORTA ^= (1 << PA2);

        _delay_ms(600);
    }
}
