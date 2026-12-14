#ifndef HX_STDLIB_H
#define HX_STDLIB_H

/** @file
 * The C library's <stdlib.h>. abort is all it holds so far.
 *
 * The compiler calls abort on its own: the SH-2 has no instruction for __builtin_trap, which
 * is a call of abort here. So a program may link it without naming it. */

#ifdef __cplusplus
extern "C" {
#endif

/** Ends the program on the fatal error screen (<hx/fatal.h>), with the message "abort" and the
 * registers as they are at the call, and never returns.
 *
 * PC on the screen is where the call returns to, as PR is. No register is the call's own: R4
 * is what the caller left there.
 *
 * Past what the C standard says: no signal is raised, as there is none, and nothing is done
 * ahead of the screen. The call is hx_fatal's in all else: it masks the SH-2's interrupts,
 * takes VDP2 as its own, stops the CPU it is made on alone, and may be made anywhere hx_fatal
 * may. */
void abort(void) __attribute__((noreturn));

#ifdef __cplusplus
}
#endif

#endif /* !HX_STDLIB_H */
