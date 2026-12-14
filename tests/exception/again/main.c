#include <stdint.h>

#include <hx/fatal.h>
#include <hx/test.h>

/* An exception with the fatal error screen under way: no second screen of text, which would
 * come to the exception again, but the back screen alone, in red.
 *
 * The screen is given a record at an address that is no multiple of 4, so its first read of
 * the record is an address error. The screen does not return, so the report is closed ahead
 * of the call, and the picture is the run's screenshot to show. */

/* In Work RAM-H, 1 past a multiple of 4 */
#define RECORD 0x06080001

int
main(void)
{
        hx_test_equal("record.low", RECORD & 3, 1);
        hx_test_end();
        hx_fatal_with("A record that is not read", (const hx_fatal_registers_t *)RECORD);
}
