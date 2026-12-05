
#include "timer.h"
#include <avr/io.h>

#define TIMER_COMPARE_VALUE 77

void Timer_Init(void)
{
    // Stop Timer1 during configuration.
    TCCR1A = 0;
    TCCR1B = 0;

    // Reset counter.
    TCNT1 = 0;

    // Configure CTC mode.
    TCCR1B |= (1 << WGM12);

    // Configure approximately 10 ms interrupts.
    OCR1A = TIMER_COMPARE_VALUE;

    // Clear any pending compare-match flag.
    TIFR |= (1 << OCF1A);

    // Enable Timer1 Compare Match A interrupt.
    TIMSK |= (1 << OCIE1A);
}

void Timer_Start(void)
{
    // Start Timer1 with prescaler 1024.
    TCCR1B |= (1 << CS12) | (1 << CS10);
}

void Timer_Stop(void)
{
    // Stop Timer1.
    TCCR1B &= ~((1 << CS12) | (1 << CS11) | (1 << CS10));
}
