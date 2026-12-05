
#include <avr/io.h>

/*
 * Start the first process.
 *
 * The initial process stack is already prepared by Process_InitStack().
 * r25:r24 contains the initial stack pointer.
 */
.global ContextSwitch_Start
.type ContextSwitch_Start, @function

ContextSwitch_Start:
    cli

    /* Install the process stack pointer. */
    sts 0x5E, r25
    sts 0x5D, r24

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

    /* Restore SREG and the original r0. */
    pop r0
    sts 0x5F, r0
    pop r0

    /* Enter the first process. */
    reti

.size ContextSwitch_Start, .-ContextSwitch_Start


/*
 * Timer1 Compare A interrupt.
 *
 * ATmega16 TIMER1_COMPA vector = __vector_6.
 */
.global __vector_6
.type __vector_6, @function

__vector_6:

    /* Save r0 and the current status register. */
    push r0
    in r0, 0x3F
    push r0

    /* Save r1 and maintain the AVR-GCC zero-register convention. */
    push r1
    clr r1

    /* Save all remaining CPU registers. */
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

    /*
     * Pass the current stack pointer to the C scheduler helper.
     * AVR-GCC passes the first 16-bit argument in r25:r24.
     */
    in r24, 0x3D
    in r25, 0x3E

    call ContextSwitch_SelectNextStack

    /*
     * The returned stack pointer is in r25:r24.
     * Install it before restoring the selected process.
     */
    sts 0x5E, r25
    sts 0x5D, r24

    /* Restore the selected process's registers. */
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

    /* Restore SREG and original r0. */
    pop r0
    sts 0x5F, r0
    pop r0

    /* Resume the selected process. */
    reti

.size __vector_6, .-__vector_6
