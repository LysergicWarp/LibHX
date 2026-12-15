# Checks

A program builds in one of two forms. The checked form carries checks, [the SDK's](#the-sdks-checks)
and the program's own, and a check that fails ends on the [fatal error screen](fatal.md). The
plain form leaves them out.

```c
#include <stdint.h>

#include <hx/check.h>

#define ROOM 8

/* What a level's file says it holds */
static volatile uint32_t objects = 9;

int
main(void)
{
        hx_check(objects <= ROOM, "More objects than the list holds");

        for (;;) {
        }
}
```

The program's Makefile picks the form:

```make
HX_CHECKED:= 1
```

- `1` is the checked form. The plain form is taken when `HX_CHECKED` is not set.
- `hx_check` does nothing when its condition holds. When it does not, the program ends on the
  fatal error screen.
- In the plain form `hx_check` is no code and no text. Its condition is not worked out, so
  nothing the program needs done goes in it.
- What follows a check runs in the plain form whether the condition holds or not. A check
  does not end a path: code that cannot go on without the condition tests it itself.
- `HX_CHECKED` is 1 in the checked form's sources and 0 in the plain form's, once
  `<hx/check.h>` is included. A program has code of its own for one form with `#if`.

## The screen

The program above, built at `-O2` in the checked form, shows:

```
  hx fatal

  Check failed at main.c:13
  More objects than the list holds





  PC   0600420A    SR   00000001
  PR   0600420A    GBR  00000000
  MACH 00000000    MACL 00000000

  R0   060041F0    R8   00000000
  R1   06004218    R9   00000000
  R2   00000009    R10  00000000
  R3   00000000    R11  00000000
  R4   06004D5C    R12  00000000
  R5   24FFFFFF    R13  00000000
  R6   00000000    R14  00000000
  R7   00000000    R15  060FFFFC
```

- The first line of the message is the check's place: its source file, without the folders,
  and its line.
- The message follows, in up to 3 lines of 36 characters.
- The registers are the ones at the check, as [`hx_fatal`](fatal.md#the-screen) shows them
  at a call. R2 is the 9.

In the plain form the same program shows nothing, and loops.

## What a function is given

A function checks what its caller gave it with `hx_check_argument`. `list.c` of a program:

```c
#include <stdint.h>

#include <hx/check.h>

#include "list.h"

void
list_add(list_t *list, uint32_t value)
{
        hx_check_argument(list_add, list, "list is a null pointer");

        if (list->count < LIST_ROOM) {
                list->values[list->count] = value;
                list->count++;
        }
}
```

With its `list.h`:

```c
#ifndef LIST_H
#define LIST_H

#include <stdint.h>

#define LIST_ROOM 8

typedef struct {
        uint32_t count;
        uint32_t values[LIST_ROOM];
} list_t;

void list_add(list_t *list, uint32_t value);

#endif /* !LIST_H */
```

A call of `list_add` with a null pointer, in the checked form, shows:

```
  Check failed in list_add
  list is a null pointer
```

- The first argument is the function's name, as it is written. The screen names the function
  in place of a file and a line.
- PC and PR on the screen are where the function returns to: the call that gave it the null
  pointer. The program's map file says which function that address is in.
- Two kinds of call have no return of their own: a function the compiler expands in place in
  its caller, and a call it makes as a jump, the last thing its function does. The address
  is then where the calling function returns to.
- The plain form leaves it out, as it does `hx_check`.

## The SDK's checks

In the checked form the SDK's calls check the pointers they are given for a null pointer,
with the same two lines on the screen as `hx_check_argument`:

| Header | Checked for a null pointer |
| --- | --- |
| [`<string.h>`](../api/string_8h.html) | Each pointer of the four memory functions, with a length that is not 0 |
| [`<hx/cart.h>`](../api/cart_8h.html) | `hx_cart_require`'s `handler` |
| [`<hx/vdp2.h>`](../api/lib315_2include_2hx_2vdp2_8h.html) | `vdp2_scroll_format`'s `format` |
| [`<hx/text.h>`](../api/text_8h.html) | The cells and the font's glyphs of `hx_text_cells`. The text, its page and the string of the calls that write text |
| [`<hx/test.h>`](../api/test_8h.html) | The name of a row and of a note |
| [`<hx/math.h>`](../api/math_8h.html) | Every pointer of every function of libhxmath. None of a batch form given a count of 0 |

- A pointer that may be null is not checked: a null font is the primary one, and `hx_fatal`
  takes a null message. Each header says which of its pointers are checked.
- libhxmath checks the other limits its headers state too, a result of `hx_mat_mul` that is
  one of its operands among them: [Math](math.md#checks).
- The plain form checks none of them. Address 0 is the BIOS ROM, which reads without a fault.
- In the checked form `memcpy(to, from, 8)` is a call of the function, with its check. In the
  plain form the compiler may expand it in place. A copy the compiler makes on its own, of a
  structure, has no check in either.
- libhxmath's small functions are in its headers, and the checked form expands them in place
  at every optimisation level. For one of those, PC and PR on the screen are the check's own
  place, in the function of the program that made the call: `hx_vec3_add` is one.
- The checked libraries call `hx_fatal`, so the checked form is for a program built with
  `build/program.mk`: [another runtime](../in-depth/build.md#another-runtime).

## The stack

In the checked form startup writes a guard word to the stack's lowest long. A stack that runs
past its end writes over it.

```c
hx_check_stack();
```

- The call ends on the fatal error screen when the word is gone, with
  `The stack's guard word is gone`. PC on the screen is where the call returns to, and R0 is
  what was found in the word's place.
- The fatal error screen looks for the word too, whatever brought it up. With the word gone
  it has a line of its own below the registers: `The stack ran past its end`.
- The stack is 4 bytes less than in the plain form.
- In the plain form there is no guard word, and the call does nothing.

> [!NOTE]
> A function whose frame reaches past the word, with no store at it, leaves the word as it
> is. The check does not see that one.

## Two forms, two builds

- The SDK's libraries are built for the form the program names. The plain form's files are in
  `build`, and the checked form's in `build/checked`, so a change of form builds none of the
  SDK a second time.
- The form may be given on make's command line in place of the Makefile:
  `pwsh ../LibHX/tools/hx-make.ps1 HX_CHECKED=1`.
- The two forms are other code. A function's address, the program's size and its speed are
  not the same in both. What the program computes is the same.

## More detail

- API: [`<hx/check.h>`](../api/check_8h.html).
- [Switches](../reference/switches.md#hx_checked): `HX_CHECKED`.
- [The build](../in-depth/build.md#the-two-forms): where each form's files go, and what a
  change of form builds.
- [Startup and the linker script](../in-depth/startup.md#startup): the guard word's place.
- [The fatal error screen](../in-depth/fatal.md#the-line-about-the-stack): the line about
  the stack.
- [Test discs](tests.md#the-two-forms): every test runs in both forms.
