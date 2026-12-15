#ifndef HX_SRC_CHECK_H
#define HX_SRC_CHECK_H

/* The checked form's checks of what a function is given, for the library's own C and its
 * assembly. One that fails ends on the fatal error screen (libhxrt's <hx/check.h>) with
 *
 *     Check failed in <function>
 *     <what is wrong>
 *
 * and PC and PR where the function returns to. The plain form has no code for them. */

#if defined(HX_CHECKED) && HX_CHECKED

#include <hx/check.h>

#ifdef __ASSEMBLER__

        /* The end of a check that failed, in a function that has made no call: PR is still
         * the caller's. It goes on by a jump, as hx_check_argument's call does: R4 the
         * message, R5 the place */
        .macro  CHECK_FAILED function, message
        mov.l   .Lcheck_message_\@, r4
        mov.l   .Lcheck_failed_\@, r0
        sts     pr, r5
        jmp     @r0
        nop
        .align 2
.Lcheck_message_\@:
        .long   .Lcheck_text_\@
.Lcheck_failed_\@:
        .long   _hx_priv_check_argument
        .pushsection .rodata.\function, "a", @progbits
.Lcheck_text_\@:
        .asciz  "Check failed in \function\()\n\message"
        .popsection
        .endm

        /* A pointer in a register is no null pointer. It changes T alone when that holds */
        .macro  CHECK_POINTER register, function, pointer
        tst     \register, \register
        bf      .Lcheck_passed_\@
        CHECK_FAILED \function, "\pointer is a null pointer"
.Lcheck_passed_\@:
        .endm

        /* Two pointers in registers are not the same. It changes T alone when that holds */
        .macro  CHECK_APART first, second, function, message
        cmp/eq  \first, \second
        bf      .Lcheck_passed_\@
        CHECK_FAILED \function, "\message"
.Lcheck_passed_\@:
        .endm

        /* SR's S bit is clear. It changes T and r0 when that holds */
        .macro  CHECK_S function
        stc     sr, r0
        tst     #2, r0
        bt      .Lcheck_passed_\@
        CHECK_FAILED \function, "SR's S bit is set"
.Lcheck_passed_\@:
        .endm

#else

#define CHECK(function, condition, message) hx_check_argument(function, condition, message)

#endif

#else

#ifdef __ASSEMBLER__

        .macro  CHECK_POINTER register, function, pointer
        .endm

        .macro  CHECK_APART first, second, function, message
        .endm

        .macro  CHECK_S function
        .endm

#else

#define CHECK(function, condition, message) ((void)0)

#endif

#endif

#ifndef __ASSEMBLER__

#define CHECK_POINTER(function, pointer) CHECK(function, pointer, #pointer " is a null pointer")
#define CHECK_S(function) CHECK(function, HX_PRIV_MATH_S_CLEAR, "SR's S bit is set")

#endif

#endif /* !HX_SRC_CHECK_H */
