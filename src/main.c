
#define F_CPU 8000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "hardware/timer.h"

volatile uint8_t system_ticks = 0;

// Temporary timer test interrupt handler.
ISR(TIMER1_COMPA_vect)
{
    system_ticks++;
}

int main(void)
{
    DDRA = 0x07;

    Timer_Init();
    Timer_Start();

    sei();

    uint8_t last_tick = 0;

    while (1)
    {
        if ((uint8_t)(system_ticks - last_tick) >= 50)
        {
            last_tick = system_ticks;
            PORTA ^= (1 << PA0);
        }
    }

    return 0;
}
