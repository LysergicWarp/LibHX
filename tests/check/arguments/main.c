#include <stdint.h>
#include <string.h>

#include <hx/cart.h>
#include <hx/check.h>
#include <hx/font.h>
#include <hx/test.h>
#include <hx/text.h>
#include <hx/vdp2.h>

/* The checked form's checks for a null pointer, in every call of the SDK that takes a pointer.
 *
 * A failed check of the kind calls hx_priv_check_argument, and the runtime's goes on to the
 * fatal error screen. This program links one of its own in its place (../catch.sx), which keeps
 * the message and the place and comes back. So one run makes every call in turn.
 *
 * A row for each call, of 3 bits: the check failed, with the message the row's name says,
 * and from a place within the function that made the call. */

uint32_t check_try(void (*call)(void));

/* What catch.sx keeps: check_try's stack pointer, and a failed check's message and place */
uint32_t check_stack;
const char *check_message;
uint32_t check_place;

#define FAILED 1U
#define MESSAGE 2U
#define PLACE 4U

/* A call's function is no longer than this, and the place is within it */
#define CALL_SIZE 0x60U

/* Null pointers the compiler does not know the value of */
static void * volatile no_block;
static const char * volatile no_string;
static uint16_t * volatile no_cells;
static const hx_text_t * volatile no_text;
static const vdp2_scroll_t * volatile no_format;
static hx_cart_short_t * volatile no_handler;

/* A length the compiler does not know the value of */
static volatile size_t one = 1;
static volatile size_t none;

static uint8_t block[4];
static uint16_t cells[16];

/* Set after a call, so the call is no jump out of its function */
static volatile uint32_t returned;

static const hx_font_t no_glyphs = {
        .glyphs = NULL,
        .count = 1,
        .first = ' ',
        .fallback = 0,
        .width = 8,
        .height = 8
};

static const hx_text_t no_page = {
        .font = NULL,
        .page = NULL,
        .names = VDP2_NAMES_1_WORD_FLIP,
        .first = 0
};

/* A text whose page is there, and never written */
static const hx_text_t with_page = {
        .font = NULL,
        .page = cells,
        .names = VDP2_NAMES_1_WORD_FLIP,
        .first = 0
};

#define CALL(name, ...) \
        static void \
        name(void) \
        { \
                __VA_ARGS__; \
                returned = 1; \
        }

CALL(memcpy_to, (memcpy)(no_block, block, one))
CALL(memcpy_from, (memcpy)(block, no_block, one))
CALL(memmove_to, (memmove)(no_block, block, one))
CALL(memmove_from, (memmove)(block, no_block, one))
CALL(memset_block, (memset)(no_block, 0, one))
CALL(memcmp_left, returned = (uint32_t)(memcmp)(no_block, block, one))
CALL(memcmp_right, returned = (uint32_t)(memcmp)(block, no_block, one))

/* A call by name with a small fixed length: a call of the function in the checked form, where
 * the plain form may expand it in place */
CALL(memset_name, memset(no_block, 0, 8))
CALL(cart_handler, hx_cart_require(0, no_handler, NULL))
CALL(scroll_format, vdp2_scroll_format(no_format))
CALL(cells_cells, returned = hx_text_cells(NULL, no_cells, 1, 0))
CALL(cells_glyphs, returned = hx_text_cells(&no_glyphs, cells, 1, 0))
CALL(string_text, returned = hx_text_string(no_text, 0, 0, "A"))
CALL(string_page, returned = hx_text_string(&no_page, 0, 0, "A"))
CALL(string_string, returned = hx_text_string(&with_page, 0, 0, no_string))
CALL(fill_text, returned = hx_text_fill(no_text, 0, 0, 'A', 1))
CALL(fill_page, returned = hx_text_fill(&no_page, 0, 0, 'A', 1))
CALL(hex_text, returned = hx_text_hex(no_text, 0, 0, 0, 1))
CALL(hex_page, returned = hx_text_hex(&no_page, 0, 0, 0, 1))
CALL(decimal_text, returned = hx_text_decimal(no_text, 0, 0, 0))
CALL(decimal_page, returned = hx_text_decimal(&no_page, 0, 0, 0))
CALL(equal_name, hx_test_equal(no_string, 0, 0))
CALL(note_name, hx_test_note(no_string, 0))

/* With a length of 0 a null pointer is no error */
CALL(none_memcpy, (memcpy)(no_block, no_block, none))
CALL(none_memmove, (memmove)(no_block, no_block, none))
CALL(none_memset, (memset)(no_block, 0, none))
CALL(none_memcmp, returned = (uint32_t)(memcmp)(no_block, no_block, none))

/* A font that is not 8 by 8 dots gives no cell, and its glyphs are not looked at */
static const hx_font_t other_size = {
        .glyphs = NULL,
        .count = 1,
        .first = ' ',
        .fallback = 0,
        .width = 8,
        .height = 16
};

CALL(none_glyphs, returned = hx_text_cells(&other_size, cells, 1, 0) + 1)

static uint32_t
same(const char *one_text, const char *other)
{
        while (*one_text != '\0' && *one_text == *other) {
                one_text++;
                other++;
        }
        return *one_text == *other;
}

/* A call that is to fail its check, with the message's two lines */
static void
fails(const char *name, void (*call)(void), const char *message)
{
        uint32_t got = 0;

        check_message = "";
        check_place = 0;
        if (check_try(call)) {
                got |= FAILED;
        }
        if (same(check_message, message)) {
                got |= MESSAGE;
        }
        if (check_place - (uint32_t)(uintptr_t)call < CALL_SIZE) {
                got |= PLACE;
        }
        hx_test_equal(name, got, FAILED | MESSAGE | PLACE);
}

/* A call that is to return */
static void
holds(const char *name, void (*call)(void))
{
        uint32_t failed;

        returned = 0;
        failed = check_try(call);
        hx_test_equal(name, failed | (returned << 1), 2);
}

int
main(void)
{
        hx_test_equal("checked", HX_CHECKED, 1);

        fails("memcpy.to", memcpy_to, "Check failed in memcpy\nto is a null pointer");
        fails("memcpy.from", memcpy_from, "Check failed in memcpy\nfrom is a null pointer");
        fails("memmove.to", memmove_to, "Check failed in memmove\nto is a null pointer");
        fails("memmove.from", memmove_from,
            "Check failed in memmove\nfrom is a null pointer");
        fails("memset.block", memset_block, "Check failed in memset\nblock is a null pointer");
        fails("memcmp.left", memcmp_left, "Check failed in memcmp\nleft is a null pointer");
        fails("memcmp.right", memcmp_right, "Check failed in memcmp\nright is a null pointer");
        fails("memset.by-name", memset_name, "Check failed in memset\nblock is a null pointer");
        fails("cart.handler", cart_handler,
            "Check failed in hx_cart_require\nhandler is a null pointer");
        fails("scroll.format", scroll_format,
            "Check failed in vdp2_scroll_format\nformat is a null pointer");
        fails("cells.cells", cells_cells,
            "Check failed in hx_text_cells\ncells is a null pointer");
        fails("cells.glyphs", cells_glyphs,
            "Check failed in hx_text_cells\nfont->glyphs is a null pointer");
        fails("string.text", string_text,
            "Check failed in hx_text_string\ntext is a null pointer");
        fails("string.page", string_page,
            "Check failed in hx_text_string\ntext->page is a null pointer");
        fails("string.string", string_string,
            "Check failed in hx_text_string\nstring is a null pointer");
        fails("fill.text", fill_text, "Check failed in hx_text_fill\ntext is a null pointer");
        fails("fill.page", fill_page,
            "Check failed in hx_text_fill\ntext->page is a null pointer");
        fails("hex.text", hex_text, "Check failed in hx_text_hex\ntext is a null pointer");
        fails("hex.page", hex_page,
            "Check failed in hx_text_hex\ntext->page is a null pointer");
        fails("decimal.text", decimal_text,
            "Check failed in hx_text_decimal\ntext is a null pointer");
        fails("decimal.page", decimal_page,
            "Check failed in hx_text_decimal\ntext->page is a null pointer");
        fails("equal.name", equal_name,
            "Check failed in hx_test_equal\nname is a null pointer");
        fails("note.name", note_name, "Check failed in hx_test_note\nname is a null pointer");

        holds("none.memcpy", none_memcpy);
        holds("none.memmove", none_memmove);
        holds("none.memset", none_memset);
        holds("none.memcmp", none_memcmp);
        holds("none.glyphs", none_glyphs);

        hx_test_end();
        hx_test_show();
        for (;;) {
        }
}
