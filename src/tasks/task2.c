
#include <avr/io.h>

#include "../kernel/scheduler.h"

void Task2_Run(void)
{
    while (1)
    {
        PORTA ^= (1 << PA1);

        Scheduler_DelayTicks(150);
    }
}
