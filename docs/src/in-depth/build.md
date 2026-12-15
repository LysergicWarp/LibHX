# The build

How a program's build is put together, past what
[Your first program](../start/first-program.md) needs.

## The libraries build with the program

A program builds the SDK's libraries from the clone into its own build folder, `HX_OUT`. Nothing
is written beside the sources, and the clone is left as it is.

Each library has a make of its own, which decides what is out of date. It runs on every build
of the program.

## What the SDK fixes

Every object, the SDK's and the program's, is compiled with these:

| Flag | Why |
| --- | --- |
| `-m2 -mb` | The SH-2, big-endian |
| `-ffreestanding` | The compiler assumes no C library |
| `-ffunction-sections -fdata-sections` | A section for each function and object, so a link drops what a program does not use |
| `-fno-delete-null-pointer-checks` | Address 0 is the BIOS ROM and reads without a fault, so an access through a pointer does not prove it non-null |

The calling convention is GCC's default.

With `-ffreestanding` the compiler expands no call of a C library function in place.
`<string.h>` names its functions as macros on the compiler's builtins as well, so a `memset` of
a small fixed size is still a few instructions and no call. Not in the
[checked form](#the-two-forms): there the header has no such macro, and every call by name is
a call of the function, which checks its pointers.

A program's C++ is built without exceptions and run-time type information. The first use of a
local static object takes no lock, and a destructor of a static object is not handed to a C++
runtime.

The program's own flags come first on the command line, so none of them undoes what the SDK
fixes.

## The SDK's own sources

The libraries are C23 at `-O2`, whatever the program's level, with these warnings as errors:

```
-Wall -Wextra -Wshadow -Wundef -Wvla -Wdouble-promotion -Werror
-Wstrict-prototypes -Wmissing-prototypes
```

A program takes them or leaves them. `HX_WARNINGS` names the first line and `HX_C_WARNINGS` the
second, which is for C alone. They come with `program.mk`, so a setting that uses them is given
with `=`:

```make
HX_PROGRAM_CFLAGS= -std=c23 -O2 $(HX_WARNINGS) $(HX_C_WARNINGS)
```

## The link

- The linker script places every section. One it does not name stops the link.
- What nothing reaches from startup is dropped.
- libgcc is the compiler's own, for what the compiler calls.
- The compiler calls `memcpy` and `memset` too, for an object copied or zeroed. Those are
  libhxrt's.
- The linker's warnings stop the link.

## Settings are symbols

A choice the SDK leaves to the program is a setting in its Makefile. It reaches the link as a
symbol, so the libraries are the same archives whatever a program picks. `HX_STACK`,
`HX_STACK_SIZE`, `HX_CART_JOIN` and `HX_IP_FIRST_READ` are the ones so far. `HX_FONT` reaches
the link as an object, [below](#the-fonts). `HX_CHECKED` picks other archives:
[the two forms](#the-two-forms).

[Switches](../reference/switches.md) lists what a program may toggle.

## The two forms

`HX_CHECKED` is the one setting that does not reach the link as a symbol. The checked form's
checks are code in the libraries, so each form has objects and archives of its own:

| Form | The SDK's objects and archives |
| --- | --- |
| Plain | `HX_OUT` |
| Checked | `HX_OUT/checked` |

- A build makes the one form the program names. The other form's files stay as they are, so
  a change of form builds none of the SDK a second time.
- The checked form's sources, the SDK's and the program's, are compiled with `HX_CHECKED`
  defined as 1. The plain form's are given no define: its command lines, and so its bytes,
  are what they would be without the checked form.
- `<hx/check.h>` defines `HX_CHECKED` as 0 where the build has not defined it.
- The program's own objects are in one folder for both forms. A change of form builds them
  anew.
- The fonts are built for each form as the libraries are. They hold no check.
- A library alone takes the form the same way: `make HX_OUT=<folder> HX_CHECKED=1`. A folder
  holds one form's objects, and a build of the other form into it makes them all anew.

## The fonts

The SDK's fonts are in `fonts/`, in no library. They build with the program as the libraries
do, into two things:

| File | What |
| --- | --- |
| `HX_OUT/fonts.a` | An archive, a member a font |
| `HX_OUT/fonts/primary-<font>.o` | For each font, an object that defines `hx_font` as that font |

- The link takes the one object `HX_FONT` names, then the archive. So the fonts are the same
  files whatever font a program picks, as the libraries are.
- In the checked form both are under `HX_OUT/checked`: [the two forms](#the-two-forms).
- That object's definition of `hx_font` is an ordinary one. A second definition, in the
  program, stops the link.
- What nothing reaches is dropped, as everywhere: a font that is not named holds no bytes.
  The primary font is in every program: startup's entries for the SH-2's exceptions end on
  the [fatal error screen](fatal.md), which is in that font.

## What is built anew

- A changed flag builds every object of the program anew.
- A changed setting builds what it goes into.
- A change to a makefile does both.

A value given on make's command line counts as a change.

## The same bytes anywhere

The same sources and toolchain give the same archives, program and disc image, byte for byte,
wherever the clone and the build folder are.

- Debug data names the program's folder as `.` and the clone as `LibHX`.
- An archive holds no time, owner or mode of its members.
- Every date on a disc is its Release Date.

## The toolchain image

`tools/image` holds the image's Dockerfile:

- binutils 2.47 and GCC 16.2.0 for the SH-2, as `sh2eb-elf-`
- GNU make
- xorriso

The image holds nothing of the SDK. Every input is pinned: the base image by digest, its
packages by a snapshot's date, the sources by checksum.

## Another runtime

A program that does not use `program.mk` includes `build/libs.mk` alone, for the include paths,
the archives and the primary font's object. [Build settings](../reference/build.md#libsmk)
lists what it gives.

The checked form's libraries do not link there. A failed check calls `hx_fatal`, and the
checked form's fatal error screen reads the stack's guard word at `hx_stack_start`, a name of
libhxrt's linker script. libhxmath's checked form is one of them: its headers take
`<hx/check.h>` in and its failed checks end in libhxrt. Its plain form takes no header of the
runtime and links alone.
