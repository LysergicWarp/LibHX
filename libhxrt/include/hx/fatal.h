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
 *   - The vector's number, for hx_fatal_with and for an exception.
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
 * on.
 *
 * The first SH-2 comes to the screen without a call too. Startup puts an entry on every
 * vector from 4 to 127 but the NMI's (<hx/start.h>), and each shows the vector's number, the
 * registers the exception or the interrupt came over, and a message:
 *   - "Illegal instruction", vector 4. PC is the instruction's address.
 *   - "Illegal instruction in a delay slot", vector 6. PC is where the branch ahead of it
 *     goes.
 *   - "Address error", vector 9, and "DMA address error", vector 10. PC is past the
 *     instruction the SH-2 came from.
 *   - "No handler for this vector", for every other: a trap, an interrupt, a vector the
 *     SH-2 keeps to itself. PC is past the instruction the SH-2 came from.
 *
 * PC and SR are the two the SH-2 stored, and R15 is the stack pointer ahead of those two
 * stores. With R15 no multiple of 4 the SH-2 cannot store them, whatever the exception was,
 * and comes to the address error's vector. The message then has two more lines that say so.
 * R15 is the stack pointer ahead of the address error's own two stores, and PC and SR are
 * what the memory at the stack holds.
 *
 * abort (<stdlib.h>) and a return from main end on the screen as well.
 *
 * An exception with the screen under way gets no second screen: it would come again from the
 * second as it did from the first. The back screen alone is shown then, in red.
 *
 * In the checked form of a build (<hx/check.h>) the screen has one more line, two lines below
 * the registers, when the guard word at the stack's end is not what startup wrote: "The stack
 * ran past its end". It is there whatever brought the screen up. */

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
 * never returns. It is for a program's own handler of an exception, which has the registers
 * the exception interrupted.
 *
 * A null message shows none. With null registers no vector and no register shows. */
void hx_fatal_with(const char *message, const hx_fatal_registers_t *registers)
    __attribute__((noreturn));

#ifdef __cplusplus
}
#endif

#endif /* !HX_FATAL_H */
