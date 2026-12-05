
#include "display_manager.h"

#include "lcd.h"
#include "../kernel/process.h"
#include "../kernel/scheduler_stats.h"

#include <stdint.h>
#include <stddef.h>
#include <avr/io.h>
#include <avr/interrupt.h>

#define BUTTON_NEXT     PD2
#define BUTTON_PREVIOUS PD3

#define BUTTON_MASK ((1 << BUTTON_NEXT) | (1 << BUTTON_PREVIOUS))

#define DEBOUNCE_SAMPLES 3
#define DISPLAY_REFRESH_TICKS 20
#define DISPLAY_PAGE_COUNT 4

static uint8_t current_page = 0;

static uint8_t next_count = 0;
static uint8_t previous_count = 0;

static uint8_t next_pressed = 0;
static uint8_t previous_pressed = 0;

static uint32_t last_sample_tick = 0;
static uint32_t last_render_tick = 0;

static uint8_t initialized = 0;
static uint8_t first_render = 1;

void DisplayManager_Update(void)
{
    SchedulerStats snapshot;
    SchedulerStats_GetSnapshot(&snapshot);

    uint8_t old_sreg = SREG;
    cli();

    if (!initialized)
    {
        DDRD &= ~BUTTON_MASK;
        PORTD |= BUTTON_MASK;
        initialized = 1;
    }

    uint8_t buttons = (~PIND) & BUTTON_MASK;

    if (snapshot.total_ticks != last_sample_tick)
    {
        last_sample_tick = snapshot.total_ticks;

        /* NEXT button debounce */
        if (buttons & (1 << BUTTON_NEXT))
        {
            if (next_count < DEBOUNCE_SAMPLES)
                next_count++;

            if (next_count == DEBOUNCE_SAMPLES && !next_pressed)
            {
                next_pressed = 1;
                current_page = (current_page + 1) % DISPLAY_PAGE_COUNT;
                first_render = 1;
            }
        }
        else
        {
            next_count = 0;
            next_pressed = 0;
        }

        /* PREVIOUS button debounce */
        if (buttons & (1 << BUTTON_PREVIOUS))
        {
            if (previous_count < DEBOUNCE_SAMPLES)
                previous_count++;

            if (previous_count == DEBOUNCE_SAMPLES && !previous_pressed)
            {
                previous_pressed = 1;

                current_page =
                    (current_page + DISPLAY_PAGE_COUNT - 1)
                    % DISPLAY_PAGE_COUNT;

                first_render = 1;
            }
        }
        else
        {
            previous_count = 0;
            previous_pressed = 0;
        }
    }

    uint8_t should_render =
        first_render ||
        (snapshot.total_ticks - last_render_tick >= DISPLAY_REFRESH_TICKS);

    if (should_render)
    {
        ProcessControlBlock *current = Process_GetCurrent();
        uint8_t pid = (current != NULL) ? current->pid : 0;

        /*
         * Keep interrupts disabled during LCD writes so another
         * task cannot interrupt an LCD transaction.
         */
        LCD_ShowPage(current_page, &snapshot, pid);

        last_render_tick = snapshot.total_ticks;
        first_render = 0;
    }

    SREG = old_sreg;
}
