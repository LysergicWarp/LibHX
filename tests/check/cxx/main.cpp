#include <stdint.h>

#include <hx/check.h>
#include <hx/test.h>

/* <hx/check.h> from C++, in both forms of the build.
 *
 * Every check here holds. A condition is worked out once in the checked form and not at all
 * in the plain one, and hx_check_stack links from C++ where the checked form has it. */

namespace {

/* How often a check's condition was worked out */
volatile uint32_t asked;

uint32_t
ask(uint32_t value)
{
        asked = asked + 1;
        return value;
}

} // namespace

int
main()
{
        const volatile uint32_t *pointer = &asked;

        hx_check(ask(1) == 1, "A call as the condition");
        hx_test_equal("condition.asked", asked, HX_CHECKED);

        hx_check(pointer, "A pointer as the condition");
        hx_check(pointer != nullptr && ask(2) == 2, "Two conditions");
        hx_test_equal("conditions.asked", asked, 2 * HX_CHECKED);

        hx_check_argument(main, pointer != nullptr && ask(3) == 3, "What a function was given");
        hx_test_equal("argument.asked", asked, 3 * HX_CHECKED);

        hx_check_stack();
        hx_test_equal("stack.check.returned", 1, 1);

        hx_test_end();
        hx_test_show();
        for (;;) {
        }
}
