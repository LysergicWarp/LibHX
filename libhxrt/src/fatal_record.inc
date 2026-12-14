/* hx_priv_fatal_record, for the entries of the fatal error screen that come with no record: a
 * call, and a return from main. An assembly file includes this.
 *
 * It puts the registers as they are on the stack, as the record the screen takes
 * (hx_fatal_registers_t), and masks the SH-2's interrupts on the way. PC is PR, where the
 * function under way returns to, and the vector is 0.
 *
 * After it r15 is the record. r0 and r1 are not what they were, and every other register is. */

#include "layout.h"

/* SR's interrupt mask, all four bits */
#define HX_PRIV_SR_MASK 0xF0

        .macro  hx_priv_fatal_record
        /* The record from its end down. SR and PR go ahead of the mask, as stores that take
         * no register. PR is in PC's place */
        stc.l   sr, @-r15
        sts.l   pr, @-r15

        /* The vector's place holds r0 until the mask is up */
        mov.l   r0, @-r15
        stc     sr, r0
        or      #HX_PRIV_SR_MASK, r0
        ldc     r0, sr
        mov.l   @r15, r0

        sts.l   macl, @-r15
        sts.l   mach, @-r15
        stc.l   gbr, @-r15
        sts.l   pr, @-r15
        /* r15's place is filled once r0 is kept */
        add     #-4, r15
        .irp    register, r14, r13, r12, r11, r10, r9, r8, r7, r6, r5, r4, r3, r2, r1, r0
        mov.l   \register, @-r15
        .endr

        /* r15 as it came is the address past the record */
        mov     r15, r0
        add     #HX_FATAL_REGISTERS_T_SIZE, r0
        mov.l   r0, @(HX_FATAL_REGISTERS_R + (15 * 4), r15)

        /* No vector: 0 there, and the screen is told to show none */
        mov     r15, r1
        add     #HX_FATAL_REGISTERS_VECTOR, r1
        mov     #0, r0
        mov.l   r0, @r1
        .endm
