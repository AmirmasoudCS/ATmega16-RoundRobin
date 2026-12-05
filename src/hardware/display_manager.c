#include "display_manager.h"

#include "lcd.h"
#include "../kernel/process.h"
#include "../kernel/scheduler.h"
#include "../kernel/scheduler_stats.h"
#include "../policies/round_robin.h"

#include <stdint.h>
#include <stddef.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>

#define BUTTON_NEXT     PD2     /* INT0 */
#define BUTTON_PREVIOUS PD3     /* INT1 */

#define BUTTON_DEBOUNCE_TICKS 5     /* about 50 ms  */
#define DISPLAY_REFRESH_TICKS 20    /* about 200 ms */
#define DISPLAY_PAGE_COUNT    5

/* The LCD that shows the pages. A second LCD could be driven the same way. */
static const Lcd *const lcd = &lcd_main;

typedef struct
{
    volatile uint8_t pending;       /* set by the interrupt          */
    volatile uint16_t stamp;        /* tick of that interrupt        */
    uint16_t last_accepted;
    uint8_t has_accepted;
} Button;

static Button button_next;
static Button button_previous;

static uint8_t current_page = 0;
static uint8_t redraw_needed = 1;
static uint16_t last_render_tick = 0;

static SchedulerStats snapshot;     /* static: keeps it off the task stack */

void DisplayManager_Init(void)
{
    DDRD &= (uint8_t)~((1 << BUTTON_NEXT) | (1 << BUTTON_PREVIOUS));
    PORTD |= (uint8_t)((1 << BUTTON_NEXT) | (1 << BUTTON_PREVIOUS));

    /* INT0 and INT1 trigger on the falling edge (button pulls to ground). */
    MCUCR &= (uint8_t)~((1 << ISC00) | (1 << ISC10));
    MCUCR |= (uint8_t)((1 << ISC01) | (1 << ISC11));

    GIFR = (uint8_t)((1 << INTF0) | (1 << INTF1));
    //GICR |= (uint8_t)((1 << INT0) | (1 << INT1));
}

ISR(INT0_vect)
{
    if (!button_next.pending)
    {
        button_next.stamp = Scheduler_GetTick16();
        button_next.pending = 1;
    }
}

ISR(INT1_vect)
{
    if (!button_previous.pending)
    {
        button_previous.stamp = Scheduler_GetTick16();
        button_previous.pending = 1;
    }
}

/* Returns 1 if the button was pressed (bounces are filtered out). */
static uint8_t Button_Take(Button *button)
{
    uint8_t sreg = SREG;
    cli();

    uint8_t pending = button->pending;
    uint16_t stamp = button->stamp;
    button->pending = 0;

    SREG = sreg;

    if (!pending)
        return 0;

    if (button->has_accepted &&
        (uint16_t)(stamp - button->last_accepted) < BUTTON_DEBOUNCE_TICKS)
    {
        return 0;
    }

    button->last_accepted = stamp;
    button->has_accepted = 1;
    return 1;
}

static char StateLetter(uint8_t state)
{
    switch (state)
    {
        case PROCESS_RUNNING: return '*';
        case PROCESS_READY:   return 'R';
        case PROCESS_BLOCKED: return 'B';
        default:              return '?';
    }
}

static void SetRow(uint8_t row)
{
    Lcd_SetCursor(lcd, row, 0);
}

/* Every row is written with exactly 16 characters, so no clearing is needed. */

/* Page 0: last application task that ran, and the state of each task. */
static void DrawPage0(void)
{
    SetRow(0);
    Lcd_PrintP(lcd, PSTR("LAST RUN TASK   "));

    SetRow(1);
    Lcd_PrintP(lcd, PSTR("PID:"));
    Lcd_PrintChar(lcd, snapshot.last_task_pid ?
                       (char)('0' + snapshot.last_task_pid) : '-');
    Lcd_PrintChar(lcd, ' ');

    for (uint8_t i = 0; i < PROCESS_MAX_COUNT - 1; i++)
    {
        const ProcessControlBlock *process = Process_GetByIndex(i);

        Lcd_PrintChar(lcd, (char)('1' + i));
        Lcd_PrintChar(lcd, process ? StateLetter(process->state) : '?');

        if (i < PROCESS_MAX_COUNT - 2)
            Lcd_PrintChar(lcd, ' ');
    }

    Lcd_PrintP(lcd, PSTR("  "));
}

/* Page 1: ticks each process has run. */
static void DrawPage1(void)
{
    SetRow(0);
    Lcd_PrintP(lcd, PSTR("P1:"));
    Lcd_PrintNumber(lcd, snapshot.task_ticks[0] % 10000, 4);
    Lcd_PrintP(lcd, PSTR(" P2:"));
    Lcd_PrintNumber(lcd, snapshot.task_ticks[1] % 10000, 4);
    Lcd_PrintP(lcd, PSTR(" "));

    SetRow(1);
    Lcd_PrintP(lcd, PSTR("P3:"));
    Lcd_PrintNumber(lcd, snapshot.task_ticks[2] % 10000, 4);
    Lcd_PrintP(lcd, PSTR(" ID:"));
    Lcd_PrintNumber(lcd, snapshot.task_ticks[3] % 10000, 4);
    Lcd_PrintP(lcd, PSTR(" "));
}

/* Page 2: scheduler totals. */
static void DrawPage2(void)
{
    SetRow(0);
    Lcd_PrintP(lcd, PSTR("SCHEDULER STATS "));

    SetRow(1);
    Lcd_PrintP(lcd, PSTR("T:"));
    Lcd_PrintNumber(lcd, snapshot.total_ticks % 1000000UL, 6);
    Lcd_PrintP(lcd, PSTR(" SW:"));
    Lcd_PrintNumber(lcd, snapshot.context_switches % 10000UL, 4);
}

/* Page 3: scheduling configuration. */
static void DrawPage3(void)
{
    SetRow(0);
    Lcd_PrintP(lcd, PSTR("CONFIGURATION   "));

    SetRow(1);
    Lcd_PrintP(lcd, PSTR("ROUND ROBIN Q:"));
    Lcd_PrintNumber(lcd, RR_QUANTUM_TICKS, 2);
}

/* Page 4: stack bytes used by each process (diagnostics). */
static void DrawPage4(void)
{
    for (uint8_t row = 0; row < 2; row++)
    {
        SetRow(row);
        Lcd_PrintP(lcd, PSTR("STK "));

        for (uint8_t column = 0; column < 2; column++)
        {
            uint8_t index = (uint8_t)(row * 2 + column);
            const ProcessControlBlock *process = Process_GetByIndex(index);

            Lcd_PrintChar(lcd, (char)('1' + index));
            Lcd_PrintChar(lcd, ':');
            Lcd_PrintNumber(lcd, Process_StackUsed(process), 3);

            if (column == 0)
                Lcd_PrintChar(lcd, ' ');
        }

        Lcd_PrintChar(lcd, ' ');
    }
}

static void DrawCurrentPage(void)
{
    switch (current_page)
    {
        case 0:  DrawPage0(); break;
        case 1:  DrawPage1(); break;
        case 2:  DrawPage2(); break;
        case 3:  DrawPage3(); break;
        default: DrawPage4(); break;
    }
}

void DisplayManager_Update(void)
{
    uint16_t now = Scheduler_GetTick16();

    if (Button_Take(&button_next))
    {
        current_page = (uint8_t)((current_page + 1) % DISPLAY_PAGE_COUNT);
        redraw_needed = 1;
    }

    if (Button_Take(&button_previous))
    {
        current_page = (uint8_t)((current_page + DISPLAY_PAGE_COUNT - 1) %
                                 DISPLAY_PAGE_COUNT);
        redraw_needed = 1;
    }

    if (redraw_needed ||
        (uint16_t)(now - last_render_tick) >= DISPLAY_REFRESH_TICKS)
    {
        SchedulerStats_GetSnapshot(&snapshot);
        DrawCurrentPage();

        last_render_tick = now;
        redraw_needed = 0;
    }
}