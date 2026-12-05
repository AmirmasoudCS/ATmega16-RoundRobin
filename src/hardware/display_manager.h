#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

/* Configure the NEXT (INT0) and PREVIOUS (INT1) page buttons. */
void DisplayManager_Init(void);

/* Handle button presses and redraw the LCD. Call it from the idle task. */
void DisplayManager_Update(void);

#endif