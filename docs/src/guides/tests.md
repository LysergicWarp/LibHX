# Test discs

A test is a disc: a program that leaves a report in work RAM, a row for each thing it checks.
`tools/hx-test.ps1` builds each test, runs it on Beetle Saturn and reads the report.

## Write a test

A test is a folder `tests/<group>/<name>` of the clone. The group is what it tests: `startup`,
`cartridge`. Its `main.c`:

```c
#include <stdint.h>

#include <hx/math.h>
#include <hx/test.h>

int
main(void)
{
        hx_test_equal("mul", (uint32_t)hx_mul(HX_FIX16(3), HX_FIX16(0.5)), HX_FIX16(1.5));
        hx_test_equal("sin", (uint32_t)hx_sin(HX_DEG(90)), HX_FIX14(1));
        hx_test_end();
        hx_test_show();
        for (;;) {
        }
}
```

- `hx_test_equal` adds a row, which passes when the two numbers are the same.
- `hx_test_end` closes the report.
- `hx_test_show` puts the report on screen, for [a run on a console](#see-the-report-on-a-console).
- The loop keeps it there. A return from `main` ends on the
  [fatal error screen](fatal.md#abort-and-main).

A value that is only to be read, with nothing to pass or fail, is a note:

```c
hx_test_note("sin.30", (uint32_t)hx_sin(HX_DEG(30)));
```

A note is a line of the report and of the screen. It is no row: the counts leave it out.
After a run of the script it is in the test's `report.txt`.

Its `Makefile`:

```make
HX_SOURCES:= main.c
include ../../../build/test.mk
```

A test that needs a cartridge in the slot names the core's option for it:

```make
HX_SOURCES:= main.c
HX_TEST_CORE_OPTIONS:= beetle_saturn_cart=extram4
include ../../../build/test.mk
```

Tests of a group that share a source keep it in the group's folder, and name it as `../main.c`.

## Check the picture

A test that draws names the picture its run is to show, and the script compares a screenshot
with it:

```make
HX_SOURCES:= main.c
HX_TEST_SCREEN_WIDTH:= 320
HX_TEST_SCREEN_LINES:= 112:001f 112:7c00
HX_TEST_SCREEN_BORDER:= 0000
include ../../../build/test.mk
```

- `HX_TEST_SCREEN_LINES` is the picture from the top: 112 lines of red, then 112 of blue.
- A colour is 4 hexadecimal digits, the 15 bits VDP2 has it in: what `VDP2_RGB` gives.
- `HX_TEST_SCREEN_BORDER` is the colour around the picture.
- The screenshot is taken after the report is there, so the program keeps its picture on
  screen past `hx_test_end`.

A picture whose lines hold more than one colour goes in a file, which
`HX_TEST_SCREEN_PICTURE` names in place of `HX_TEST_SCREEN_LINES`:

```
# A red square of 8 by 8 pixels at the top left of a blue screen
8 8:001f 312:7c00
216 320:7c00
```

- A line is a count of lines of the picture, then their runs of pixels from the left.
- The pixels of a line add up to the width. The build stops on a line where they do not.
- `----` in place of a colour is pixels of any colour: for what a test has no way to know,
  a register's number on the fatal error screen for one.

## Press the pad's buttons

A test that reads a pad names the buttons its run presses:

```make
HX_SOURCES:= main.c
HX_TEST_INPUTS:= 1000:0:4:1 1012:0:4:0
include ../../../build/test.mk
```

- A change is `<frame>:<port>:<button>:<held>`. This one holds Up on the first port's pad from
  frame 1000, and lets it go at frame 1012.
- The frame counts from 1 and the port from 0.
- A button is the number of a libretro joypad's. Up is 4.
- A program starts some 700 frames into a run, after the console's own start.

`hx_test_pad_temp` reads a Saturn pad's buttons in a test, for the time being:

```c
if (hx_test_pad_temp(0) & HX_TEST_PAD_UP_TEMP) {
        /* Up is held on the first port's pad */
}
```

It is removed once the SDK reads peripherals through the SMPC.

## See the report on a console

A console has no script to read work RAM. `hx_test_show`, the last call of the test above,
puts the report on screen as text. A report of five rows and a note:

```
rows 5, failed 2
bad.01                00000001 00000101
bad.05                00000005 00000105
value.02              abcd0002
row.00                00000000
row.03                00000003
row.04                00000004
```

- The first line counts the rows and the ones that fail. It is green when every row passes.
- A red line is a row that fails: its name, what it got, what was wanted.
- A white line is a note: its name and its value.
- A green line is a row that passes: its name and what it got.
- The rows that fail come first, then the notes, then the rows that pass.
- 27 lines fit. With more, the last line of the screen counts the ones not shown.
- A program that does not reach the call shows no text.
- The call takes VDP2 as its own. A test that checks a picture of its own does without it.

`hx_test_bands` shows the rows without a font or a scroll screen, a band of colour for each:
green for a row that passes, red for one that fails. It is for a test whose text does not
show.

## Run the tests

```
pwsh tools/hx-test.ps1 -Runner <folder> -RunnerImage <image> -Bios <file>
```

With no test named, every test runs. A test is named as `<group>/<name>`:

```
pwsh tools/hx-test.ps1 -Runner <folder> -RunnerImage <image> -Bios <file> startup/high-stack
```

```
pass startup/high-stack plain: 28 rows
pass startup/high-stack checked: 28 rows
2 runs passed. Results in <clone>/out
```

## The two forms

The script runs a test twice: built in the plain form, and built in the
[checked form](checks.md). Each run has to pass, so a check changes no result.

A test whose result is one form's alone names that form:

```make
HX_SOURCES:= main.c
HX_TEST_FORMS:= plain
include ../../../build/test.mk
```

- A picture that holds an address of the test's own code is one form's: the code is at
  other addresses in the other.
- A test of a check that fails is the checked form's.
- `-Form plain` and `-Form checked` run one form of every test named.
- A test's sources see `HX_CHECKED`, as any program's do.

> [!NOTE]
> The script runs the emulator through a program that drives a libretro core without a window.
> That program is not part of the SDK. [The test flow](../in-depth/tests.md#the-runner) says what
> the script asks of one.

## The tests so far

| Test | Checks |
| --- | --- |
| `startup/high-stack` | What `main` finds, with the stack at the top of Work RAM-H |
| `startup/low-stack` | The same with the stack below the program |
| `startup/returned` | The fatal error screen a return from `main` ends on: its message, and the registers as `main` left them |
| `cartridge/none` | What startup finds in the cartridge slot, and `hx_cart_require`, with no cartridge |
| `cartridge/backup` | The same with a backup memory cartridge |
| `cartridge/1mb`, `cartridge/4mb` | The same with each RAM cartridge, and that its memory holds |
| `cartridge/1mb-joined`, `cartridge/4mb-joined` | The same with `HX_CART_JOIN` set |
| `libc/memory` | `memcpy`, `memmove`, `memset` and `memcmp`, at every length up to 72 bytes and every alignment |
| `libc/abort` | `abort`'s picture: its message, and the registers as they are at the call, each at a known value |
| `math/cxx` | The math headers from C++, linked against the archive |
| `vdp2/back-color` | VDP2's start and screen mode, and the back screen in one colour with the border in it too |
| `vdp2/back-lines` | The same with a colour for each line, and a black border |
| `vdp2/cells` | NBG0 as tiles over the back screen: two palettes, the flips, a transparent dot, the screen's corners |
| `vdp2/planes` | NBG3's four planes in tiles of 16 by 16 dots, 256 colours and pattern names of two words, with NBG1 in front |
| `text/primary` | The text calls with the primary font: every glyph, a string, numbers, a code the font does not hold, and places past the page's edges |
| `text/own-font` | A font of the test's own, one of its sources, as cells, a string and hexadecimal digits, with pattern names of two words |
| `report/text` | `hx_test_show`'s picture: the three colours, the order of the lines, a name cut to its 21 characters |
| `report/text-fit` | The same with as many lines as fit |
| `report/text-more` | The same with more lines than fit, the ones not shown passing |
| `report/text-more-fails-fit` | The same with as many rows that fail as lines shown, the ones not shown passing |
| `report/text-more-failed` | The same with a row that fails among the ones not shown |
| `report/text-full` | The same with a full report |
| `report/text-own` | The same with the test's own report, after `hx_test_end` |
| `report/bands` | `hx_test_bands`'s picture: both colours, the gap after a fifth row, no band for a note |
| `report/bands-all` | The same with as many rows as bands |
| `report/bands-more` | The same with more rows than bands, the rows without a band passing |
| `report/bands-more-failed` | The same with a row without a band failing |
| `report/bands-full` | The same with a full report |
| `report/bands-own` | The same with the test's own rows, after `hx_test_end` |
| `pad-temp/buttons` | `hx_test_pad_temp`: each button of the first port's pad on its own |
| `fatal/call` | `hx_fatal`'s picture: the message, and the registers as they are at the call, each at a known value |
| `fatal/with` | `hx_fatal_with`'s picture: a vector, a record's registers, and a message of more lines than fit, with a line that goes on in the next |
| `fatal/bare` | The same with a null message and null registers |
| `fatal/mode` | The same from a screen of 352 by 240, with null registers |
| `fatal/dirty` | The same from a screen with a mosaic, a window, a scroll, a colour offset, colour calculation and the colour RAM's mode set |
| `exception/vectors` | The vector table as `main` finds it: the SDK's entries, and the BIOS's on the NMI's vector |
| `exception/illegal` | The fatal error screen an undefined code ends on: the message, the vector, PC at the code, and the registers the exception came over, each at a known value |
| `exception/slot` | The same for an undefined code in a branch's delay slot, with PC where the branch goes |
| `exception/trap` | The same for a trap whose vector has no handler |
| `exception/address` | The same for a long stored at an address that is no multiple of 4 |
| `exception/address-one`, `exception/address-two`, `exception/address-three` | The same for a trap taken with the stack pointer at 1, 2 and 3 past a multiple of 4 |
| `exception/dma` | The same for the DMA address error's entry, entered by a trap |
| `exception/again` | An address error within the fatal error screen: the back screen alone, in red |
| `check/left-out` | The plain form: a check's condition is not worked out, and `hx_check_stack` does nothing, with the stack run past its end |
| `check/failed` | The checked form: a check that holds goes on, and the fatal error screen a check that fails ends on, with its place and its message |
| `check/stack` | The same screen for `hx_check_stack` with the stack run past its end: its message, the caller's PC and PR, and the screen's line about the stack |
| `check/stack-abort` | That line after `abort`, with the stack run past its end |
| `check/low-stack` | The checked form's guard word with the stack below the program: there at `main`'s start, and a second later |
| `check/cxx` | `<hx/check.h>` from C++, in both forms: checks that hold, and how often a condition is worked out |
| `check/arguments` | The checked form's checks for a null pointer in the SDK's calls: each call in turn, its message and the caller's address, with a failed check caught in place of the screen |
| `check/argument-screen` | The fatal error screen `vdp2_scroll_format` ends on with a null pointer, with the caller's PC and PR |
| `check/math` | libhxmath's checks, a row a function: in the checked form each of its pointers null in turn, as `check/arguments` has them, and SR's S bit set where the result depends on it. In both forms the function's result, the same in the two. Then a row for each other limit broken, in the checked form |
| `check/math-o0` | The same built without optimisation: the same results, and a failed check of a function of the headers still has its place in the function that made the call |

Every test but the `vdp2`, `text`, `report` and `fatal` ones, `libc/abort`,
`startup/returned`, every `exception` one but `exception/vectors`, and `check/failed`,
`check/stack`, `check/stack-abort` and `check/argument-screen` ends with `hx_test_show`, so
its disc shows its report on a console.
`pad-temp/buttons` shows it from the start and after each button: on a console the buttons
are pressed by hand, in the order of its rows.

## More detail

- API: [`<hx/test.h>`](../api/test_8h.html).
- [Scripts](../reference/scripts.md#hx-testps1): every option of `hx-test.ps1`.
- [Build settings](../reference/build.md#testmk): the settings of a test's Makefile.
- [The test flow](../in-depth/tests.md): the report's text, the places of the text and of
  the bands on screen, the two builds, the screenshot, the results folder.
