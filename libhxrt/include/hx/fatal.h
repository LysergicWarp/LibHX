#ifndef HX_FATAL_H
#define HX_FATAL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @file
 * The fatal error screen: a message and the SH-2's registers as text, for an error a program
 * cannot go on from.
 *
 *     if (!level) {
 *             hx_fatal("No level data");
 *     }
 *
 * A call masks the SH-2's interrupts, puts the screen up and never returns.
 *
 * The screen is 40 columns by 28 lines of the primary font, white on blue, with a black
 * border:
 *   - "hx fatal" on the second line.
 *   - The message from the fourth line, in 4 lines of 36 columns. A line end in the message
 *     starts a line, and a line of more than 36 characters goes on in the next. What is past
 *     the fourth line is not shown. A code the font does not hold shows the font's fallback
 *     glyph, or nothing where the fallback is none of the font's glyphs.
 *   - The vector's number, for hx_fatal_with alone.
 *   - PC, SR, PR, GBR, MACH and MACL, then R0 to R15, each as 8 hexadecimal digits.
 *
 * The picture is 224 lines of 320 pixels, without interlace, whatever the screen mode was. The
 * system clock is left as it is: on its setting for 352 pixels the picture is what the chip
 * gives for 320 there. From a width for a 31 kHz or a Hi-Vision monitor it is what the chip
 * gives without the reset it asks for.
 *
 * A call takes VDP2 as its own. It writes every register of the chip that a program writes, so
 * nothing the program had set is left on, shows NBG0 alone, and writes within the first 32
 * kbytes of VRAM, and colours 1 and 17 of the colour RAM. A picture the program had is gone.
 * The primary font is 8 by 8 dots: with another size no text shows, and the screen is blue.
 *
 * It uses the register maps, the primary font and the stack it is called on, 256 bytes of it at
 * most. It calls nothing of the C library.
 *
 * A call stops the CPU it is made on, and nothing else: DMA, the SCU's DSP, the sound CPU and
 * the second SH-2 are left as they are. It may be made anywhere on the first SH-2, in an
 * interrupt handler too. Made on the second SH-2 it stops that one alone, and the first runs
 * on. */

/** The SH-2's registers at an error, for hx_fatal_with.
 *
 * pc and sr come last, as an exception leaves them on the stack: sr, and pc below it. A handler
 * that pushes the others below them, vector first and R0 last, has the record at its stack
 * pointer. */
typedef struct {
        /** R0 to R15. R15 is the stack pointer at the error: for an exception, the one ahead
         * of the SH-2's two pushes */
        uint32_t r[16];
        /** The procedure register: where the function under way returns to */
        uint32_t pr;
        /** The global base register */
        uint32_t gbr;
        /** The multiply and accumulate registers */
        uint32_t mach;
        /** @copydoc mach */
        uint32_t macl;
        /** The number of the exception's vector. Its low 8 bits are shown */
        uint32_t vector;
        /** The program counter */
        uint32_t pc;
        /** The status register */
        uint32_t sr;
} hx_fatal_registers_t;

/** Shows the fatal error screen with a message and the registers as they are at the call, and
 * never returns.
 *
 * PC is where the call returns to, as PR is. SR is the one at the call, ahead of the mask.
 * R0 to R7 are what the caller left in them: R4 is message.
 *
 * A null message shows none. */
void hx_fatal(const char *message) __attribute__((noreturn));

/** Shows the fatal error screen with a message, a vector's number and the registers given, and
 * never returns. It is for an exception's handler, which has the registers the exception
 * interrupted.
 *
 * A null message shows none. With null registers no vector and no register shows. */
void hx_fatal_with(const char *message, const hx_fatal_registers_t *registers)
    __attribute__((noreturn));

#ifdef __cplusplus
}
#endif

#endif /* !HX_FATAL_H */
