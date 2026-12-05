#include <avr/io.h>

/* ATmega16 I/O addresses used with IN/OUT (written as numbers on purpose). */
#define IO_SREG 0x3F
#define IO_SPH  0x3E
#define IO_SPL  0x3D

/*
 * Register frame layout (push order, 33 bytes):
 *   r0, SREG, r1, r2, r3 ... r31
 * The interrupt (or the initial frame built by Process_Create) additionally
 * holds the 2-byte return address above this frame.
 */

.macro RESTORE_CONTEXT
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
    pop r0
    out IO_SREG, r0
    pop r0
.endm

/*
 * void ContextSwitch_Start(uint8_t *initial_sp)
 * The pointer arrives in r25:r24.
 */
.global ContextSwitch_Start
.type ContextSwitch_Start, @function
ContextSwitch_Start:
    cli
    out IO_SPH, r25
    out IO_SPL, r24
    RESTORE_CONTEXT
    reti
.size ContextSwitch_Start, .-ContextSwitch_Start

/*
 * Timer1 Compare Match A interrupt.
 * On the ATmega16 this is vector 6, i.e. __vector_6.
 */
.global __vector_6
.type __vector_6, @function
__vector_6:
    push r0
    in r0, IO_SREG
    push r0
    push r1
    clr r1
    push r2
    push r3
    push r4
    push r5
    push r6
    push r7
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15
    push r16
    push r17
    push r18
    push r19
    push r20
    push r21
    push r22
    push r23
    push r24
    push r25
    push r26
    push r27
    push r28
    push r29
    push r30
    push r31

    /* Pass the current stack pointer in r25:r24 (first C argument). */
    in r24, IO_SPL
    in r25, IO_SPH
    call ContextSwitch_SelectNextStack

    /* The returned stack pointer is in r25:r24. */
    out IO_SPH, r25
    out IO_SPL, r24

    RESTORE_CONTEXT
    reti
.size __vector_6, .-__vector_6