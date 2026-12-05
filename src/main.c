#define F_CPU 8000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

volatile uint8_t system_ticks =0;

ISR(TIMER1_COMPA_vect){
    system_ticks++;
}

int main(void)
{
    DDRA = 0x07;

    while (1)
    {
        PORTA = 0x07;
    }

    return 0;
}