#include <stdint.h>

#include <hx/check.h>

/* A check that fails unless value is 1. It is in a file of its own, as this file's name and
 * the check's line here are in the picture of the test that ends on it. */
void fails(uint32_t value);

void
fails(uint32_t value)
{
        hx_check(value == 1, "A check that fails on purpose");
}
