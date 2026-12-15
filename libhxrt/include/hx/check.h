#ifndef HX_CHECK_H
#define HX_CHECK_H

/** @file
 * The checked form of a build, and a program's own checks.
 *
 * A program is built in one of two forms (HX_CHECKED, build/program.mk). The plain form is
 * the program as it ships. The checked form is for finding errors: the SDK's libraries are
 * built with their checks in, and a check that fails ends on the fatal error screen
 * (<hx/fatal.h>).
 *
 *     hx_check(count <= ROOM, "More objects than the list holds");
 *
 * hx_check is a check of the program's own. In the plain form it is no code.
 *
 * The checked form has, so far:
 *   - hx_check.
 *   - A guard word at the stack's end. Startup writes it to the stack's lowest long, so the
 *     stack is 4 bytes less. A stack that runs past its end writes over it. hx_check_stack
 *     looks for it. The fatal error screen looks for it too, whatever brought the screen up,
 *     and has a line of its own when the word is gone: "The stack ran past its end".
 *
 * The two forms are other code: a function's address, the program's size and its speed are
 * not the same in both. What a program computes is the same.
 *
 * An assembly file may include this. It gets HX_CHECKED, and nothing else. */

/** 1 in the checked form and 0 in the plain form, for \#if and for C alike. The build
 * defines it for the checked form, and this header does where the build has not. */
#ifndef HX_CHECKED
#define HX_CHECKED 0
#endif

#ifndef __ASSEMBLER__

#include <hx/fatal.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The check itself, one for each form. The plain form's compiles the condition and the
 * message, so both forms take the same source, and works neither out */
#if HX_CHECKED
#define HX_PRIV_CHECK(condition, message) \
        ((condition) ? (void)0 : hx_fatal("Check failed at " __FILE_NAME__ ":" \
            HX_PRIV_CHECK_TEXT(__LINE__) "\n" message))
#else
#define HX_PRIV_CHECK(condition, message) \
        ((void)sizeof(!(condition)), (void)sizeof("" message))
#endif

#define HX_PRIV_CHECK_TEXT(value) HX_PRIV_CHECK_TEXT_OF(value)
#define HX_PRIV_CHECK_TEXT_OF(value) #value

/** A check. When condition holds it does nothing. When it does not, it ends on the fatal
 * error screen and never returns, with the registers as hx_fatal has them at a call and the
 * message
 *
 *     Check failed at <file>:<line>
 *     <message>
 *
 * The file is the source file's name without its folders, and the line is the check's.
 * message is an ordinary string literal. It goes below the place, in what the place leaves of
 * the screen's 4 lines of 36 columns: 3 lines, with a place of 36 characters or fewer.
 *
 * In the plain form it is no code and no text. condition is not worked out there, so nothing
 * the program needs done belongs in it. And what follows a check runs there whether condition
 * holds or not: a check does not end a path. A function that is to return a value returns
 * one after it, and code that cannot go on without condition tests it itself.
 *
 * It may be used anywhere hx_fatal may be called. */
#define hx_check(condition, message) HX_PRIV_CHECK(condition, message)

/** Looks for the guard word at the stack's end. With the word as startup wrote it the call
 * does nothing. With another value there it ends on the fatal error screen and never
 * returns, with the message
 *
 *     Check failed in hx_check_stack
 *     The stack's guard word is gone
 *
 * PC on the screen is where the call returns to, as PR is. R0 is the value found in the word's
 * place, and R1 that place.
 *
 * In the plain form there is no guard word, and the call does nothing.
 *
 * The word is the stack's lowest long (hx_stack_start, <hx/start.h>). The stack pointer is
 * not looked at, so the call may be made on another stack, and anywhere hx_fatal may be
 * called. A function with a frame that reaches past the word, and no store at it, leaves the
 * word as it is. */
#if HX_CHECKED
void hx_check_stack(void);
#else
static inline void
hx_check_stack(void)
{
}
#endif

#ifdef __cplusplus
}
#endif

#endif /* !__ASSEMBLER__ */

#endif /* !HX_CHECK_H */
