#define F_CPU 8000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

volatile uint8_t system_ticks =0;

ISR(TIMER1_COMPA_vect){
    system_ticks++;
}

void timer1_init(void){
    TCCR1A = 0;
    TCCR1B = (1<<WGM12);
    OCR1A = 77; //10 ms per interrupt
    TIMSK |= (1 << OCIE1A);
    TCCR1B |= (1<<CS12)|(1<<CS10);
    sei();
}

int main(void){
    
    DDRA = 0x07;
    timer1_init();
    uint8_t last_tick = 0;
    while (1)
    {
        if((uint8_t)(system_ticks-last_tick) >= 50){
            last_tick = system_ticks;
            PORTA ^= (1<<PA0);
        }
    }
    return 0;
}