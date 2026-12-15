#include <hx/fatal.h>

#include <stddef.h>

#include <hx/check.h>
#include <hx/font.h>
#include <hx/hw/315/vdp2.h>
#include <hx/start.h>

#include "layout.h"
#include "stack.h"
#include "vectors.h"

/* The screen of hx_fatal and hx_fatal_with, entered with the SH-2's interrupts masked from
 * fatal_entry.sx, from abort.sx and from start.sx, and what an exception's entry comes to,
 * from exception.sx.
 *
 * It is to work with the rest of the runtime broken, so it calls nothing: no C library, and
 * none of the compiler's own routines. A shift is by a constant, there is no division, and
 * every store is to the chip or to a volatile object, which the compiler does not turn into
 * a call of memset. */

/* layout.h against the type: hx_fatal fills the record by layout.h's offsets */
#define FIELD(field, offset) \
        static_assert(offsetof(hx_fatal_registers_t, field) == (offset), \
            "hx_fatal_registers_t." #field " is not at " #offset)

FIELD(r, HX_FATAL_REGISTERS_R);
FIELD(pr, HX_FATAL_REGISTERS_PR);
FIELD(gbr, HX_FATAL_REGISTERS_GBR);
FIELD(mach, HX_FATAL_REGISTERS_MACH);
FIELD(macl, HX_FATAL_REGISTERS_MACL);
FIELD(vector, HX_FATAL_REGISTERS_VECTOR);
FIELD(pc, HX_FATAL_REGISTERS_PC);
FIELD(sr, HX_FATAL_REGISTERS_SR);
static_assert(sizeof(hx_fatal_registers_t) == HX_FATAL_REGISTERS_T_SIZE,
    "hx_fatal_registers_t is not HX_FATAL_REGISTERS_T_SIZE bytes");

/* VRAM: the page of pattern names, the back screen's colour, and the cells: an empty one, then
 * the font's glyphs */
#define NAMES 0x00000
#define BACK 0x02000
#define CELLS 0x04000

/* A page is 64 by 64 pattern names */
#define PAGE_SHIFT 6
#define PAGE_NAMES 4096

/* A cell of 16 colours is 8 rows of two words */
#define CELL_WORDS 16

/* The glyphs a code of 8 bits reaches */
#define GLYPHS 256

/* A colour of 5 bits each, as a word of the colour RAM holds it */
#define RGB(red, green, blue) ((uint16_t)(((blue) << 10) | ((green) << 5) | (red)))

/* A palette for each colour of text, its colour 1 the ink: white for what the error is, and a
 * paler blue for the screen's own words */
#define WHITE 0
#define PALE 1
#define INK(palette) (((palette) << 4) + 1)

/* A pattern name of one word: a palette in the top 4 bits, then a cell's number, which counts
 * 32 bytes of VRAM */
#define NAME(palette, cell) ((uint16_t)(((palette) << 12) | ((CELLS >> 5) + (cell))))

/* The word between PRIR and CCRSA, which is reserved */
#define RESERVED_FE (VDP2_PRIR + 2)

/* The cycle pattern of NBG0's two reads, T0 and T1, with no access in the six other timings */
#define CYCLE_NAMES_PATTERNS 0x04FF
#define CYCLE_NONE 0xFFFF

/* Reads of TVSTAT until the display goes on without a vertical blank seen: some frames */
#define BLANK_READS 0x40000

/* The screen's places, in characters. The left margin, and the two columns of registers: a
 * name, then its number */
#define LEFT 2
#define RIGHT 19
#define NUMBER 5

#define TITLE_ROW 1
#define MESSAGE_ROW 3
#define MESSAGE_ROWS 4
#define MESSAGE_COLUMNS 36
#define VECTOR_ROW 8
#define VECTOR_NUMBER 7
#define CONTROL_ROW 10
#define GENERAL_ROW 14
#define STACK_ROW 23

/* 1 once the screen is under way, and never 0 again. An exception that comes after that is
 * the screen's own, or one of the memory it reads, and gets no second screen */
static volatile uint8_t entered;

static volatile uint16_t *
vram(uint32_t offset)
{
        return (volatile uint16_t *)(uintptr_t)(VDP2_VRAM + offset);
}

/* The glyphs of the primary font that have a cell */
static uint32_t
glyphs(void)
{
        return hx_font->count < GLYPHS ? hx_font->count : GLYPHS;
}

/* Every register a program writes at the value a reset leaves there, the display off first.
 * But for the cycle patterns, which are no access, and the coordinate increments of NBG0 and
 * NBG1, which are 1 */
static void
start(void)
{
        VDP2->tvmd = 0;
        VDP2->exten = 0;
        VDP2->vrsize = 0;
        VDP2->ramctl = 0;

        for (uint32_t address = VDP2_CYCA0L; address <= VDP2_COBB; address += 2) {
                if (address != RESERVED_FE) {
                        *(volatile uint16_t *)address = (address <= VDP2_CYCB1U) ? CYCLE_NONE : 0;
                }
        }

        VDP2->zmxin0 = 1;
        VDP2->zmyin0 = 1;
        VDP2->zmxin1 = 1;
        VDP2->zmyin1 = 1;
}

/* The back screen in one colour, written ahead of its table's address, which counts words */
static void
back(uint16_t color)
{
        *vram(BACK) = color;
        VDP2->bktau = 0;
        VDP2->bktal = BACK >> 1;
}

/* The display goes on in a vertical blank, as the chip asks, at 320 by 224 with a black
 * border and no interlace. The display is off, so the chip may say blank on every line. Where
 * it never says so, the count ends the wait */
static void
show(void)
{
        for (uint32_t reads = BLANK_READS; reads; reads--) {
                if (VDP2->tvstat & VDP2_TVSTAT_VBLANK) {
                        break;
                }
        }
        VDP2->tvmd = VDP2_TVMD_DISP;
}

/* Four dots of a glyph's row as a word of a cell: 4 bits a dot, 1 for a dot of the glyph */
static uint16_t
dots(uint32_t bits)
{
        return (uint16_t)(((bits & 8) << 9) | ((bits & 4) << 6) | ((bits & 2) << 3) | (bits & 1));
}

/* The empty cell and the font's glyphs as cells, and the whole page as the empty cell */
static void
cells(void)
{
        volatile uint16_t *to = vram(CELLS);
        const uint8_t *row = hx_font->glyphs;

        for (uint32_t at = 0; at < CELL_WORDS; at++) {
                *to++ = 0;
        }
        /* A row of 8 dots is two words, its left half first */
        for (uint32_t rows = glyphs() << 3; rows; rows--) {
                const uint32_t bits = *row++;

                *to++ = dots(bits >> 4);
                *to++ = dots(bits & 15);
        }

        to = vram(NAMES);
        for (uint32_t name = 0; name < PAGE_NAMES; name++) {
                *to++ = NAME(WHITE, 0);
        }
}

/* A code's glyph at a place of the screen. A code the font does not hold is the font's
 * fallback glyph, or the empty cell where that is none of the glyphs with a cell */
static void
put(uint32_t column, uint32_t row, uint32_t palette, uint32_t code)
{
        uint32_t glyph = (code & 0xFF) - hx_font->first;
        uint32_t cell = 0;

        /* A code below the first glyph's wraps to a count past every glyph */
        if (glyph >= glyphs()) {
                glyph = hx_font->fallback;
        }
        if (glyph < glyphs()) {
                cell = 1 + glyph;
        }
        vram(NAMES)[(row << PAGE_SHIFT) + column] = NAME(palette, cell);
}

/* One of the screen's own words */
static void
word(uint32_t column, uint32_t row, const char *text)
{
        while (*text != '\0') {
                put(column, row, PALE, (uint8_t)*text);
                column++;
                text++;
        }
}

/* The top digits of a value, in hexadecimal */
static void
number(uint32_t column, uint32_t row, uint32_t value, uint32_t digits)
{
        for (; digits; digits--) {
                put(column, row, WHITE, (uint8_t)"0123456789ABCDEF"[value >> 28]);
                value <<= 4;
                column++;
        }
}

/* A register: its name, then its 8 digits */
static void
named(uint32_t column, uint32_t row, const char *name, uint32_t value)
{
        word(column, row, name);
        number(column + NUMBER, row, value, 8);
}

/* The message in its lines. A line end starts a line, and so does the character past a line's
 * last column. What is past the last line is left out */
static void
lines(const char *message)
{
        uint32_t column = 0;
        uint32_t row = 0;

        for (; *message != '\0'; message++) {
                if (*message == '\n') {
                        column = 0;
                        row++;
                } else {
                        if (column == MESSAGE_COLUMNS) {
                                column = 0;
                                row++;
                        }
                        if (row < MESSAGE_ROWS) {
                                put(LEFT + column, MESSAGE_ROW + row, WHITE, (uint8_t)*message);
                        }
                        column++;
                }
                if (row >= MESSAGE_ROWS) {
                        return;
                }
        }
}

static void
registers_shown(const hx_fatal_registers_t *registers, uint32_t show_vector)
{
        if (show_vector) {
                word(LEFT, VECTOR_ROW, "VECTOR");
                number(LEFT + VECTOR_NUMBER, VECTOR_ROW, registers->vector << 24, 2);
        }

        named(LEFT, CONTROL_ROW, "PC", registers->pc);
        named(RIGHT, CONTROL_ROW, "SR", registers->sr);
        named(LEFT, CONTROL_ROW + 1, "PR", registers->pr);
        named(RIGHT, CONTROL_ROW + 1, "GBR", registers->gbr);
        named(LEFT, CONTROL_ROW + 2, "MACH", registers->mach);
        named(RIGHT, CONTROL_ROW + 2, "MACL", registers->macl);

        /* R0 to R7 down the left, R8 to R15 down the right */
        for (uint32_t general = 0; general < 16; general++) {
                const uint32_t row = GENERAL_ROW + (general & 7);
                const uint32_t tens = general >= 10;
                uint32_t column = general < 8 ? LEFT : RIGHT;

                number(column + NUMBER, row, registers->r[general], 8);
                put(column, row, PALE, 'R');
                column++;
                if (tens) {
                        put(column, row, PALE, '1');
                        column++;
                }
                put(column, row, PALE, '0' + (tens ? general - 10 : general));
        }
}

#if HX_CHECKED

/* The checked form's line for the stack, below the registers: there when the guard word at
 * the stack's end is not what startup wrote, whatever the error was */
static void
stack_shown(void)
{
        const char *text = "The stack ran past its end";
        uint32_t column = LEFT;

        if (*(const volatile uint32_t *)(uintptr_t)hx_stack_start == HX_PRIV_STACK_GUARD) {
                return;
        }
        for (; *text != '\0'; text++) {
                put(column, STACK_ROW, WHITE, (uint8_t)*text);
                column++;
        }
}

#endif

extern void hx_priv_fatal_screen(const char *message, const hx_fatal_registers_t *registers,
    uint32_t show_vector) __attribute__((noreturn));

/* The screen. show_vector is 0 for registers that have no vector to show */
void
hx_priv_fatal_screen(const char *message, const hx_fatal_registers_t *registers,
    uint32_t show_vector)
{
        entered = 1;

        start();
        back(RGB(0, 0, 12));

        /* With a font of another size no text is written, and NBG0 stays off */
        if (hx_font->width == 8 && hx_font->height == 8) {
                *(volatile uint16_t *)(uintptr_t)(VDP2_CRAM + (INK(WHITE) << 1)) = RGB(31, 31, 31);
                *(volatile uint16_t *)(uintptr_t)(VDP2_CRAM + (INK(PALE) << 1)) = RGB(18, 24, 31);

                cells();
                word(LEFT, TITLE_ROW, "hx fatal");
                if (message) {
                        lines(message);
                }
                if (registers) {
                        registers_shown(registers, show_vector);
                }
#if HX_CHECKED
                stack_shown();
#endif

                /* NBG0 in cells of 8 by 8 and 16 colours, its four planes the page at VRAM's
                 * start, as the registers are but for these: pattern names of one word, the
                 * screen's two reads, a priority, and the screen shown */
                VDP2->pncn0 = VDP2_PNCN_PNB;
                VDP2->cyca0l = CYCLE_NAMES_PATTERNS;
                VDP2->prina = 1;
                VDP2->bgon = VDP2_BGON_N0ON;
        }

        show();

        for (;;) {
        }
}

extern void hx_priv_exception(const hx_fatal_registers_t *registers, uint32_t stack_low)
    __attribute__((noreturn));

/* What an entry of exception.sx comes to, with the SH-2's interrupts masked: the screen, with
 * the registers the exception came over and a message for its vector. stack_low is the low
 * two bits R15 had, which are 0 unless they are what the address error was.
 *
 * An exception with the screen under way gets none: it would come again from the second
 * screen as it did from the first. The back screen alone is shown then, in red */
void
hx_priv_exception(const hx_fatal_registers_t *registers, uint32_t stack_low)
{
        const char *message = "No handler for this vector";

        if (entered) {
                start();
                back(RGB(31, 0, 0));
                show();
                for (;;) {
                }
        }

        if (registers->vector == HX_VECTOR_ILLEGAL) {
                message = "Illegal instruction";
        } else if (registers->vector == HX_VECTOR_SLOT_ILLEGAL) {
                message = "Illegal instruction in a delay slot";
        } else if (registers->vector == HX_VECTOR_DMA_ADDRESS) {
                message = "DMA address error";
        } else if (registers->vector == HX_VECTOR_ADDRESS) {
                /* The SH-2 does not store PC and SR whole at an address that is no multiple
                 * of 4, so the two on the screen are what the memory holds */
                message = stack_low ? "Address error\nR15 is no multiple of 4\n"
                    "PC and SR are not to be trusted" : "Address error";
        }
        hx_priv_fatal_screen(message, registers, 1);
}
