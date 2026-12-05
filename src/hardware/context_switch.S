
#include <avr/io.h>

.global ContextSwitch_Start
.type ContextSwitch_Start, @function

ContextSwitch_Start:

    cli

    /* Load the new process stack pointer. */
    out __SP_H__, r25
    out __SP_L__, r24

    /* Restore registers in reverse save order. */
    pop r31
    pop r30
    pop r29
    pop r28
    pop r27
    pop r26
    pop r25
    pop r24
    pop r23
    pop r22
    pop r21
    pop r20
    pop r19
    pop r18
    pop r17
    pop r16
    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop r7
    pop r6
    pop r5
    pop r4
    pop r3
    pop r2

    pop r1

    /* Restore SREG. */
    pop r0
    out __SREG__, r0

    /* Restore original r0. */
    pop r0

    /* Enter the process. */
    reti

.size ContextSwitch_Start, .-ContextSwitch_Start
