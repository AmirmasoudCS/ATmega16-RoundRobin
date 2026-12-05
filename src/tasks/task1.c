
#include <avr/io.h>

#include "../kernel/scheduler.h"

void Task1_Run(void)
{
    while (1)
    {
        PORTA ^= (1 << PA0);

        Scheduler_DelayTicks(100);
    }
}
