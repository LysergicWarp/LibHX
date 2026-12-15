#include <stdint.h>

#include <hx/check.h>
#include <hx/hw/315/vdp2.h>
#include <hx/start.h>
#include <hx/test.h>

/* The checked form's guard word with the stack below the program. The word is then the long
 * at 0x06001000, the lowest the program has in Work RAM-H. hx_check_stack finds it there at
 * main's start, and again a second later: nothing but the program writes it.
 *
 * The plain form has no guard word, and nothing here to test. */

#define LOW_STACK_START 0x06001000U

/* The frames between the two looks: about a second */
#define FRAMES 60

/* Waits for the next vertical blank's start. The display is on by then */
static void
frame(void)
{
        while (VDP2->tvstat & VDP2_TVSTAT_VBLANK) {
        }
        while (!(VDP2->tvstat & VDP2_TVSTAT_VBLANK)) {
        }
}

int
main(void)
{
        hx_test_equal("checked", HX_CHECKED, 1);
        hx_test_equal("stack.start", (uintptr_t)hx_stack_start, LOW_STACK_START);

        hx_check_stack();
        hx_test_equal("guard.at-start", 1, 1);

        /* The report so far, which turns the display on */
        hx_test_show();
        for (uint32_t count = 0; count < FRAMES; count++) {
                frame();
        }

        hx_check_stack();
        hx_test_equal("guard.a-second-later", 1, 1);

        hx_test_end();
        hx_test_show();
        for (;;) {
        }
}
