
#include "timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>

#define TIMER_COMPARE_VALUE 780

void Timer_Init(void)
{
    // Stop Timer1 while configuring it.
    TCCR1A = 0;
    TCCR1B = 0;

    // Reset counter.
    TCNT1 = 0;

    // Configure CTC mode.
    TCCR1B |= (1 << WGM12);

    // Set compare value for approximately 100 ms.
    OCR1A = TIMER_COMPARE_VALUE;

    // Enable Timer1 Compare Match A interrupt.
    TIMSK |= (1 << OCIE1A);
}

void Timer_Start(void)
{
    // Clear the prescaler selection bits.
    TCCR1B &= ~((1 << CS12) | (1 << CS11) | (1 << CS10));

    // Start Timer1 with prescaler 1024.
    TCCR1B |= (1 << CS12) | (1 << CS10);
}

void Timer_Stop(void)
{
    // Stop Timer1.
    TCCR1B &= ~((1 << CS12) | (1 << CS11) | (1 << CS10));
}
