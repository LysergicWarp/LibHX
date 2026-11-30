#include <stddef.h>
#include <stdint.h>

#include <hx/fatal.h>
#include <hx/font/unscii8.h>
#include <hx/start.h>
#include <hx/test.h>
#include <hx/vdp2.h>

/* The fatal error screen's picture. A call does not return, so the report is closed ahead of
 * it, and the picture is the run's screenshot to show.
 *
 * One of:
 *
 *     CALL   hx_fatal, entered through call.sx with every register at a known value
 *     WITH   hx_fatal_with: a vector, the registers of a record, and a message of a line that
 *            ends, one of more than 36 characters, one with a code the font does not hold,
 *            and a fifth that does not show
 *     BARE   hx_fatal_with with a null message and null registers
 *     MODE   hx_fatal_with from a screen of 352 by 240 with the border in the back screen's
 *            colour, with null registers
 *     DIRTY  hx_fatal_with from a screen with much of VDP2 set that would change the
 *            picture were it left on, with null registers */

#if defined(CALL) + defined(WITH) + defined(BARE) + defined(MODE) + defined(DIRTY) != 1
#error One of CALL, WITH, BARE, MODE and DIRTY is defined
#endif

#ifdef CALL

void fatal_call(const char *message) __attribute__((noreturn));

/* In Work RAM-L, its one object there, so its address is the same in every build: the screen
 * shows it as R4 */
HX_LOW_RAM_DATA static char message[] = "hx_fatal, by a call";

#endif

#ifdef WITH

/* A vector of more than 8 bits: 09 is what shows */
static const hx_fatal_registers_t registers = {
        .r = {
                0x00010203, 0x10111213, 0x20212223, 0x30313233,
                0x40414243, 0x50515253, 0x60616263, 0x70717273,
                0x80818283, 0x90919293, 0xA0A1A2A3, 0xB0B1B2B3,
                0xC0C1C2C3, 0xD0D1D2D3, 0xE0E1E2E3, 0xF0F1F2F3
        },
        .pr = 0x06004ABC,
        .gbr = 0x060FF000,
        .mach = 0x89ABCDEF,
        .macl = 0x01234567,
        .vector = 0x109,
        .pc = 0x0600BEEE,
        .sr = 0x000003F3
};

#endif

#ifdef DIRTY

/* The colour RAM at 24 bits a colour, and both halves of VRAM split into banks */
#define RAMCTL_DIRTY 0x2300

/* What a program may have set, each a thing that would change the fatal screen's picture were
 * it left on. Written through the map: the driver has a call for none of it */
static void
dirty(void)
{
        VDP2->ramctl = RAMCTL_DIRTY;

        /* NBG0: a mosaic of 4 by 4 dots, 256 colours, its first plane a page on, a scroll,
         * and its colours 256 on in the colour RAM */
        VDP2->mzctl = 0x3301;
        VDP2->chctla = 0x0010;
        VDP2->mpabn0 = 0x0001;
        VDP2->scxin0 = 12;
        VDP2->scyin0 = 20;
        VDP2->craofa = 0x0001;

        /* Window 0 over the whole screen, and NBG0 transparent inside it */
        VDP2->wpsx0 = 0;
        VDP2->wpsy0 = 0;
        VDP2->wpex0 = 0x03FF;
        VDP2->wpey0 = 0x01FF;
        VDP2->wctla = 0x0002;

        /* NBG0 mixed with what is behind it, at the ratio that keeps the least of it */
        VDP2->ccctl = 0x0001;
        VDP2->ccrna = 0x001F;

        /* A colour offset on NBG0 and the back screen: red up by 255 */
        VDP2->clofen = 0x0021;
        VDP2->coar = 0x00FF;
}

#endif

int
main(void)
{
        /* The picture is this font's */
        hx_test_equal("font", (uint32_t)(uintptr_t)hx_font,
            (uint32_t)(uintptr_t)&hx_font_unscii8);

#if defined(CALL)
        hx_test_equal("message.at", (uint32_t)(uintptr_t)message, 0x00200000);
        hx_test_end();
        fatal_call(message);
#elif defined(WITH)
        hx_test_end();
        hx_fatal_with("Address error\n"
            "A line of more than 36 columns goes on in the next\n"
            "A code the font lacks: \x01\n"
            "A fifth line does not show", &registers);
#elif defined(BARE)
        hx_test_end();
        hx_fatal_with(NULL, NULL);
#elif defined(DIRTY)
        vdp2_start();
        dirty();
        hx_test_equal("ramctl", VDP2->ramctl, RAMCTL_DIRTY);
        vdp2_screen(VDP2_WIDTH_320, VDP2_HEIGHT_224, VDP2_INTERLACE_NONE, VDP2_BORDER_BLACK);
        hx_test_end();
        hx_fatal_with("Over what a program had set", NULL);
#else
        /* The screen's width is all that is set here: the system clock stays the one for
         * 320 pixels */
        vdp2_start();
        vdp2_back_color(0x7FFFE, VDP2_RGB(31, 0, 0));
        vdp2_screen(VDP2_WIDTH_352, VDP2_HEIGHT_240, VDP2_INTERLACE_NONE, VDP2_BORDER_BACK);
        hx_test_equal("tvmd", VDP2->tvmd,
            VDP2_TVMD_DISP | VDP2_TVMD_BDCLMD | (VDP2_HEIGHT_240 << 4) | VDP2_WIDTH_352);
        hx_test_end();
        hx_fatal_with("From a screen of 352 by 240", NULL);
#endif
}
