
#ifndef LCD_H
#define LCD_H

#include <stdint.h>
#include "../kernel/scheduler_stats.h"

void LCD_Init(void);
void LCD_ShowPID(uint8_t pid);
void LCD_ShowStats(const SchedulerStats *stats, uint8_t page, uint8_t current_pid);

#endif
