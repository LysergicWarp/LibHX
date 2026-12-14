#include <stdint.h>

#include <hx/test.h>

/* The vector table as main finds it: an entry of the SDK's on every vector from 4 to 127 but
 * the NMI's, which is the BIOS's still.
 *
 * The entries are in the program, 6 bytes each and one after another by their vectors. The
 * CPU address error has one of its own, which is none of those. */

uint32_t *exception_table(void);

/* Startup, the program's first byte */
void hx_start(void);

#define TABLE 0x06000000U

#define VECTOR_FIRST 4U
#define VECTOR_ADDRESS 9U
#define VECTOR_NMI 11U
#define VECTOR_LAST 127U

#define ENTRY_SIZE 6U

int
main(void)
{
        const uint32_t * const table = exception_table();
        const uint32_t program = (uint32_t)(uintptr_t)hx_start;
        const uint32_t first = table[VECTOR_FIRST];
        uint32_t unlike = 0;

        for (uint32_t vector = VECTOR_FIRST; vector <= VECTOR_LAST; vector++) {
                if (vector != VECTOR_ADDRESS && vector != VECTOR_NMI
                    && table[vector] != first + ((vector - VECTOR_FIRST) * ENTRY_SIZE)) {
                        unlike++;
                }
        }

        hx_test_equal("table", (uint32_t)(uintptr_t)table, TABLE);
        hx_test_equal("entries.in-program", first >= program, 1);
        hx_test_equal("entries.unlike", unlike, 0);
        hx_test_equal("address.in-program", table[VECTOR_ADDRESS] >= program, 1);
        hx_test_equal("address.own",
            table[VECTOR_ADDRESS] != first + ((VECTOR_ADDRESS - VECTOR_FIRST) * ENTRY_SIZE), 1);
        hx_test_equal("nmi.kept", table[VECTOR_NMI] < program, 1);
        hx_test_note("entries.first", first);
        hx_test_note("address", table[VECTOR_ADDRESS]);
        hx_test_note("nmi", table[VECTOR_NMI]);

        hx_test_end();
        hx_test_show();
        for (;;) {
        }
}
