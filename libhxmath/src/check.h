#ifndef HX_SRC_CHECK_H
#define HX_SRC_CHECK_H

/* The checked form's check of a pointer a function is given, for the library's own C and its
 * assembly. A null pointer ends on the fatal error screen (libhxrt's <hx/check.h>) with
 *
 *     Check failed in <function>
 *     <pointer> is a null pointer
 *
 * and PC and PR where the function returns to. The plain form has no code for it. */

#if defined(HX_CHECKED) && HX_CHECKED

#include <hx/check.h>

#ifdef __ASSEMBLER__

        /* The pointer in a register, at the function's entry: PR is still the caller's. It
         * changes T alone when the pointer is there. A null pointer goes on by a jump, as
         * hx_check_argument's call does: R4 the message, R5 the place */
        .macro  CHECK_POINTER register, function, pointer
        tst     \register, \register
        bf      .Lcheck_passed_\@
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
        .asciz  "Check failed in \function\()\n\pointer is a null pointer"
        .popsection
.Lcheck_passed_\@:
        .endm

#else

#define CHECK_POINTER(function, pointer) \
        hx_check_argument(function, pointer, #pointer " is a null pointer")

#endif

#else

#ifdef __ASSEMBLER__

        .macro  CHECK_POINTER register, function, pointer
        .endm

#else

#define CHECK_POINTER(function, pointer) ((void)0)

#endif

#endif

#endif /* !HX_SRC_CHECK_H */
