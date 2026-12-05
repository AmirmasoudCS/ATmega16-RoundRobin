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

#define BUTTON_DEBOUNCE_TICKS 15
#define DISPLAY_REFRESH_TICKS 20
#define DISPLAY_PAGE_COUNT 4

static volatile uint8_t next_event = 0;
static volatile uint8_t previous_event = 0;

static uint8_t current_page = 0;
static uint8_t first_render = 1;

static uint8_t next_seen = 0;
static uint8_t previous_seen = 0;

static uint32_t last_next_tick = 0;
static uint32_t last_previous_tick = 0;
static uint32_t last_render_tick = 0;

/* Configure INT0 and INT1 for falling-edge detection. */
void DisplayManager_Init(void)
{
    DDRD &= ~BUTTON_MASK;
    PORTD |= BUTTON_MASK;

    /* INT0: falling edge. INT1: falling edge. */
    MCUCR &= ~((1 << ISC00) | (1 << ISC10));
    MCUCR |= (1 << ISC01) | (1 << ISC11);

    /* Clear pending external interrupt flags. */
    GIFR |= (1 << INTF0) | (1 << INTF1);

    /* Enable INT0 and INT1. */
    GICR |= (1 << INT0) | (1 << INT1);
}

/* NEXT button interrupt. */
ISR(INT0_vect)
{
    next_event = 1;
}

/* PREVIOUS button interrupt. */
ISR(INT1_vect)
{
    previous_event = 1;
}

/* Process button events and refresh the selected LCD page. */
void DisplayManager_Update(void)
{
    /* static: keeps this 40-byte struct off the small per-process stack. */
    static SchedulerStats snapshot;
    SchedulerStats_GetSnapshot(&snapshot);

    uint8_t old_sreg = SREG;
    cli();

    uint8_t next = next_event;
    uint8_t previous = previous_event;

    next_event = 0;
    previous_event = 0;

    SREG = old_sreg;

    uint32_t now = snapshot.total_ticks;

    if (next)
    {
        if (!next_seen ||
            now - last_next_tick >= BUTTON_DEBOUNCE_TICKS)
        {
            current_page =
                (current_page + 1) % DISPLAY_PAGE_COUNT;

            last_next_tick = now;
            next_seen = 1;
            first_render = 1;
        }
    }

    if (previous)
    {
        if (!previous_seen ||
            now - last_previous_tick >= BUTTON_DEBOUNCE_TICKS)
        {
            current_page =
                (current_page + DISPLAY_PAGE_COUNT - 1)
                % DISPLAY_PAGE_COUNT;

            last_previous_tick = now;
            previous_seen = 1;
            first_render = 1;
        }
    }

    if (first_render ||
        now - last_render_tick >= DISPLAY_REFRESH_TICKS)
    {
        /*
         * This code only ever runs inside the idle task, so
         * Process_GetCurrent() would always return the idle PID.
         * Show the last application task that ran instead.
         */
        LCD_ShowPage(current_page, &snapshot, snapshot.last_task_pid);

        last_render_tick = now;
        first_render = 0;
    }
}