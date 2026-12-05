#include "display_manager.h"

#include "lcd.h"
#include "../kernel/process.h"
#include "../kernel/scheduler_stats.h"

#include <stdint.h>

#define DISPLAY_PAGE_TICKS 200

static uint32_t last_update_tick = 0;
static uint8_t current_page = 0;

void DisplayManager_Update(void)
{
    SchedulerStats snapshot;
    SchedulerStats_GetSnapshot(&snapshot);

    if (snapshot.total_ticks - last_update_tick < DISPLAY_PAGE_TICKS)
        return;

    last_update_tick = snapshot.total_ticks;
    current_page = (current_page + 1) % 5;

    ProcessControlBlock *current = Process_GetCurrent();

    LCD_ShowStats(
        &snapshot,
        current_page,
        current != 0 ? current->pid : 0
    );
}