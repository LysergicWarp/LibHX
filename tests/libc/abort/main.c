#include <stdint.h>
#include <stdlib.h>

#include <hx/font.h>
#include <hx/font/unscii8.h>
#include <hx/test.h>

/* abort's picture: the fatal error screen with its message, and the registers as they are at
 * the call, each at a known value. R4 among them: abort takes no register for its message.
 *
 * abort does not return, so the report is closed ahead of it, and the picture is the run's
 * screenshot to show. */

/* The exception tests' way in: its target entered with r1 as given, and every other register
 * at a known value */
void exception_enter(uint32_t target, uint32_t r1) __attribute__((noreturn));

int
main(void)
{
        /* The picture is this font's */
        hx_test_equal("font", (uint32_t)(uintptr_t)hx_font,
            (uint32_t)(uintptr_t)&hx_font_unscii8);
        hx_test_end();
        exception_enter((uint32_t)(uintptr_t)abort, 0x89ABCDEF);
}
