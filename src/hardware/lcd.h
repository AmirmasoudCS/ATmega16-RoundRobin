
#ifndef LCD_H
#define LCD_H

#include <stdint.h>
#include "../kernel/scheduler_stats.h"

void LCD_Init(void);

void LCD_ShowPage(
    uint8_t page,
    const SchedulerStats *stats,
    uint8_t current_pid
);

#endif
