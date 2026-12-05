#include <avr/io.h>
#include <stdint.h>

#include "../kernel/scheduler.h"

/* LED 2 is on PORTA bit PA1. */
#define TASK_LED        PA1
#define BURN_ROUNDS     8     /* amount of CPU work per cycle        */
#define SLEEP_TICKS     1500    /* then sleep this many ticks (10 ms)  */

/* Keep the CPU busy for a while (one round is roughly 15 ms at 8 MHz). */
static void Task2_Work(uint8_t rounds)
{
    for (uint8_t r = 0; r < rounds; r++)
    {
        for (volatile uint16_t i = 0; i < 10000; i++)
        {
        }
    }
}

void Task2_Run(void)
{
    while (1)
    {
        /* Single-bit writes compile to SBI/CBI, so they cannot be torn by
           a context switch. */
        PORTA |= (1 << TASK_LED);
        Task2_Work(BURN_ROUNDS);
        PORTA &= ~(1 << TASK_LED);

        Scheduler_Delay(SLEEP_TICKS);
    }
}