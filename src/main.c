
#define F_CPU 8000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

#include "hardware/timer.h"

volatile uint8_t system_ticks = 0;

ISR(TIMER1_COMPA_vect)
{
    system_ticks++;
}

int main(void)
{
    cli();

    // Configure PA0, PA1 and PA2 as outputs.
    DDRA = 0x07;
    PORTA = 0x00;

    Timer_Init();
    Timer_Start();

    sei();

    uint8_t last_tick_1 = 0;
    uint8_t last_tick_2 = 0;
    uint8_t last_tick_3 = 0;

    while (1)
    {
        uint8_t current_tick = system_ticks;

        // LED 1: Toggle every 500 ms.
        if ((uint8_t)(current_tick - last_tick_1) >= 50)
        {
            last_tick_1 = current_tick;
            PORTA ^= (1 << PA0);
        }

        // LED 2: Toggle every 400 ms.
        if ((uint8_t)(current_tick - last_tick_2) >= 40)
        {
            last_tick_2 = current_tick;
            PORTA ^= (1 << PA1);
        }

        // LED 3: Toggle every 600 ms.
        if ((uint8_t)(current_tick - last_tick_3) >= 60)
        {
            last_tick_3 = current_tick;
            PORTA ^= (1 << PA2);
        }
    }

    return 0;
}
