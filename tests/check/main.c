#include <stdint.h>
#include <stdlib.h>

#include <hx/check.h>
#include <hx/font.h>
#include <hx/font/unscii8.h>
#include <hx/start.h>
#include <hx/test.h>

/* The checked form of a build, and what the plain form leaves out of it.
 *
 * A check that fails does not return, so the report is closed ahead of it, and the picture is
 * the run's screenshot to show. One of:
 *
 *     LEFT_OUT   the plain form: a check's condition is not worked out, and hx_check_stack
 *                does nothing, with the stack run past its end
 *     FAILED     the checked form: a check that holds goes on, as hx_check_stack does with
 *                the stack whole, and a check that fails ends on the fatal error screen
 *     STACK      the checked form: hx_check_stack with the stack run past its end, entered
 *                with every register at a known value
 *     ABORT      the checked form: abort with the stack run past its end, for the line
 *                the fatal error screen then has about the stack */

#if defined(LEFT_OUT) + defined(FAILED) + defined(STACK) + defined(ABORT) != 1
#error One of LEFT_OUT, FAILED, STACK and ABORT is defined
#endif

#ifdef FAILED

/* fails.c: a check that fails unless value is 1 */
void fails(uint32_t value);

#endif

#ifdef STACK

/* The exception tests' way in: its target entered with r1 as given, and every other register
 * at a known value */
void exception_enter(uint32_t target, uint32_t r1) __attribute__((noreturn));

#endif

/* The stack's size, as the tests' Makefiles set it */
#define STACK_SIZE 0x1000U

/* What deep stores, as a byte and as a long */
#define FILL 0x5AU
#define FILL_LONG 0x5A5A5A5AU

#if defined(LEFT_OUT) || defined(FAILED)

/* How often a check's condition was worked out */
static volatile uint32_t asked;

static uint32_t
ask(uint32_t value)
{
        asked++;
        return value;
}

#endif

#ifndef FAILED

/* Runs the stack past its end: a frame of the stack's whole size below main's, with a store
 * to every byte of it. What is below the stack is memory this program does not use */
static void __attribute__((noinline))
deep(void)
{
        volatile uint8_t room[STACK_SIZE];

        for (uint32_t at = 0; at < sizeof room; at++) {
                room[at] = FILL;
        }
}

/* The stack's lowest long, where the checked form's guard word is */
static uint32_t
lowest(void)
{
        return *(const volatile uint32_t *)(uintptr_t)hx_stack_start;
}

#endif

int
main(void)
{
        hx_test_equal("stack.size", (uintptr_t)hx_stack_end - (uintptr_t)hx_stack_start,
            STACK_SIZE);

#if defined(LEFT_OUT)
        hx_test_equal("checked", HX_CHECKED, 0);

        hx_check(ask(1) == 2, "A check the plain form leaves out");
        hx_test_equal("condition.asked", asked, 0);
        hx_check_argument(main, ask(1) == 2, "As a function's check of what it was given");
        hx_test_equal("argument.asked", asked, 0);

        deep();
        hx_test_equal("stack.lowest", lowest(), FILL_LONG);
        hx_check_stack();
        hx_test_equal("stack.check.returned", 1, 1);

        hx_test_end();
        hx_test_show();
#else
        /* The picture is this font's */
        hx_test_equal("font", (uint32_t)(uintptr_t)hx_font,
            (uint32_t)(uintptr_t)&hx_font_unscii8);
        hx_test_equal("checked", HX_CHECKED, 1);

#if defined(FAILED)
        hx_check(ask(1) == 1, "A check that holds");
        hx_test_equal("condition.asked", asked, 1);
        hx_check_argument(main, ask(1) == 1, "As a function's check of what it was given");
        hx_test_equal("argument.asked", asked, 2);
        hx_check_stack();
        hx_test_equal("stack.check.returned", 1, 1);

        hx_test_end();
        fails(ask(2));
#else
        hx_check_stack();
        deep();
        hx_test_equal("stack.lowest", lowest(), FILL_LONG);

        hx_test_end();
#if defined(STACK)
        /* The screen's PC and PR are then where the call would return to, which the picture
         * holds: the address enter.sx leaves in PR */
        exception_enter((uint32_t)(uintptr_t)hx_check_stack, 0x89ABCDEF);
#else
        abort();
#endif
#endif
#endif
        for (;;) {
        }
}
