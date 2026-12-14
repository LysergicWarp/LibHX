#include <stdint.h>

#include <hx/font.h>
#include <hx/font/unscii8.h>
#include <hx/test.h>

/* What a return from main ends on: the fatal error screen, with the registers as main left
 * them. main is returned.sx's, and calls this first.
 *
 * The screen does not return, so the report is closed here, and the picture is the run's
 * screenshot to show. */

void returned_report(void);

void
returned_report(void)
{
        /* The picture is this font's */
        hx_test_equal("font", (uint32_t)(uintptr_t)hx_font,
            (uint32_t)(uintptr_t)&hx_font_unscii8);
        hx_test_end();
}
