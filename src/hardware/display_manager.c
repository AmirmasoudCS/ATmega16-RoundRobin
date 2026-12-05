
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

static uint8_t candidate_buttons = 0;
static uint8_t stable_buttons = 0;
static uint8_t debounce_count = 0;

static uint32_t last_sample_tick = 0;
static uint32_t last_render_tick = 0;

static uint8_t initialized = 0;
static uint8_t first_render = 1;

void DisplayManager_Update(void)
{
    SchedulerStats snapshot;
    SchedulerStats_GetSnapshot(&snapshot);

    uint8_t previous_sreg = SREG;
    cli();

    /* Configure buttons once, using internal pull-up resistors. */
    if (!initialized)
    {
        DDRD &= ~BUTTON_MASK;
        PORTD |= BUTTON_MASK;

        initialized = 1;
    }

    /* Read the active-low buttons. */
    uint8_t raw_buttons = (~PIND) & BUTTON_MASK;

    /* Sample buttons only once per scheduler tick. */
    if (snapshot.total_ticks != last_sample_tick)
    {
        last_sample_tick = snapshot.total_ticks;

        if (raw_buttons != candidate_buttons)
        {
            candidate_buttons = raw_buttons;
            debounce_count = 0;
        }
        else if (candidate_buttons != stable_buttons)
        {
            debounce_count++;

            if (debounce_count >= DEBOUNCE_SAMPLES)
            {
                uint8_t newly_pressed =
                    candidate_buttons & ~stable_buttons;

                stable_buttons = candidate_buttons;
                debounce_count = 0;

                /* NEXT button */
                if (newly_pressed == (1 << BUTTON_NEXT))
                {
                    current_page =
                        (current_page + 1) % DISPLAY_PAGE_COUNT;

                    first_render = 1;
                }

                /* PREVIOUS button */
                else if (newly_pressed == (1 << BUTTON_PREVIOUS))
                {
                    current_page =
                        (current_page + DISPLAY_PAGE_COUNT - 1)
                        % DISPLAY_PAGE_COUNT;

                    first_render = 1;
                }
            }
        }
        else
        {
            debounce_count = 0;
        }
    }

    /* Refresh the LCD when needed. */
    if (first_render ||
        snapshot.total_ticks - last_render_tick >= DISPLAY_REFRESH_TICKS)
    {
        ProcessControlBlock *current = Process_GetCurrent();

        uint8_t current_pid = 0;

        if (current != NULL)
            current_pid = current->pid;

        LCD_ShowPage(current_page, &snapshot, current_pid);

        last_render_tick = snapshot.total_ticks;
        first_render = 0;
    }

    SREG = previous_sreg;
}
