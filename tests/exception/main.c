#include <stdint.h>

#include <hx/font.h>
#include <hx/font/unscii8.h>
#include <hx/start.h>
#include <hx/test.h>

/* What an exception ends on: the fatal error screen, with the registers the exception came
 * over, each at a known value. The screen does not return, so the report is closed ahead of
 * the exception, and the picture is the run's screenshot to show.
 *
 * One of:
 *
 *     ILLEGAL  an undefined code
 *     SLOT     an undefined code in a branch's delay slot
 *     TRAP     a trap whose vector has no handler
 *     ADDRESS  a long stored at an address that is no multiple of 4
 *     ONE      a trap taken with r15 at 1 past a multiple of 4: the SH-2's own two stores
 *              are the address error
 *     TWO      the same with r15 at 2 past a multiple of 4
 *     THREE    the same with r15 at 3 past a multiple of 4
 *     DMA      the DMA address error's entry, put on a trap's vector, and the trap taken */

#if defined(ILLEGAL) + defined(SLOT) + defined(TRAP) + defined(ADDRESS) + defined(ONE) \
    + defined(TWO) + defined(THREE) + defined(DMA) != 1
#error One of ILLEGAL, SLOT, TRAP, ADDRESS, ONE, TWO, THREE and DMA is defined
#endif

/* How far past a multiple of 4 r15 is at the trap */
#if defined(ONE)
#define PAST 1
#elif defined(TWO)
#define PAST 2
#elif defined(THREE)
#define PAST 3
#endif

void exception_enter(uint32_t target, uint32_t r1) __attribute__((noreturn));
uint32_t *exception_table(void);

/* The instructions */
#define UNDEFINED 0xFFFF
#define NOP 0x0009
#define BRA_TO_8 0xA002
#define BRA_TO_ITSELF 0xAFFE
#define TRAPA(vector) (0xC300 | (vector))
#define ADD_TO_R15(number) (0x7F00 | (number))
#define STORE_R0_AT_R1 0x2102

/* The DMA address error's vector, and two of the traps' */
#define VECTOR_DMA_ADDRESS 10
#define VECTOR_TRAP 0x20
#define VECTOR_TRAP_FREE 0x21

/* The code is in Work RAM-L, its one object there, so its address is the same in every build:
 * the screen's PC is within it */
#define CODE 0x00200000

/* Where the trap of ONE, TWO and THREE goes, within the code: the address error comes ahead
 * of the instruction there, and has its address as PC */
#define TRAP_WORDS 16
#define TRAP_TO (CODE + (TRAP_WORDS * 2))

/* What r1 is at the exception: a value like the other registers', but for ADDRESS, where it
 * is the address stored at, in Work RAM-L past the code */
#ifdef ADDRESS
#define R1 (CODE + 0x102)
#else
#define R1 0x89ABCDEF
#endif

/* The code the exception comes from */
HX_LOW_RAM_DATA static uint16_t code[] = {
#if defined(ILLEGAL)
        UNDEFINED
#elif defined(SLOT)
        BRA_TO_8,
        UNDEFINED
#elif defined(TRAP)
        TRAPA(VECTOR_TRAP_FREE)
#elif defined(ADDRESS)
        STORE_R0_AT_R1,
        BRA_TO_ITSELF,
        NOP
#elif defined(PAST)
        ADD_TO_R15(PAST),
        TRAPA(VECTOR_TRAP),
        [TRAP_WORDS] = BRA_TO_ITSELF,
        NOP
#else
        TRAPA(VECTOR_TRAP)
#endif
};

int
main(void)
{
        /* The picture is this font's */
        hx_test_equal("font", (uint32_t)(uintptr_t)hx_font,
            (uint32_t)(uintptr_t)&hx_font_unscii8);
        hx_test_equal("code.at", (uint32_t)(uintptr_t)code, CODE);

#if defined(PAST)
        exception_table()[VECTOR_TRAP] = TRAP_TO;
#elif defined(DMA)
        exception_table()[VECTOR_TRAP] = exception_table()[VECTOR_DMA_ADDRESS];
#endif

        hx_test_end();
        exception_enter(CODE, R1);
}
