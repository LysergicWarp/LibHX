#include <stdint.h>

#include <hx/check.h>
#include <hx/font.h>
#include <hx/font/unscii8.h>
#include <hx/test.h>
#include <hx/vdp2.h>

/* The fatal error screen a call of the SDK ends on in the checked form, when it is given a
 * null pointer: vdp2_scroll_format, with the runtime's own hx_priv_check_argument.
 *
 * The call is made through the exception tests' enter.sx, with every register at a known
 * value. The screen's PC and PR are where the call would return to: the address enter.sx
 * leaves in PR, which the picture holds.
 *
 * The check does not return, so the report is closed ahead of it, and the picture is the
 * run's screenshot to show. */

/* The exception tests' way in: its target entered with r1 as given, and every other register
 * at a known value */
void exception_enter(uint32_t target, uint32_t r1) __attribute__((noreturn));

/* null.sx: on to the function in r1, with a null pointer as its first argument */
void null_argument(void);

int
main(void)
{
        /* The picture is this font's */
        hx_test_equal("font", (uint32_t)(uintptr_t)hx_font,
            (uint32_t)(uintptr_t)&hx_font_unscii8);
        hx_test_equal("checked", HX_CHECKED, 1);

        hx_test_end();
        exception_enter((uint32_t)(uintptr_t)null_argument,
            (uint32_t)(uintptr_t)vdp2_scroll_format);
}
