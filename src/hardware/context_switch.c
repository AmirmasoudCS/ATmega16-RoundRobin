#include "context_switch.h"

#include "../kernel/scheduler.h"

uint8_t *ContextSwitch_SelectNextStack(uint8_t *current_sp)
{
    return Scheduler_Tick(current_sp);
}