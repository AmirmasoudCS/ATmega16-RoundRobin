
#include <avr/io.h>

#include "../kernel/scheduler.h"

void Task3_Run(void)
{
    while (1)
    {
        PORTA ^= (1 << PA2);

        Scheduler_DelayTicks(200);
    }
}
