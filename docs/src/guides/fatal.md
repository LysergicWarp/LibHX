# Fatal errors

`hx_fatal` ends a program on a screen of text: a message, and the SH-2's registers as they
are at the call. The SH-2's exceptions, `abort` and a return from `main` end on it too.

```c
#include <stddef.h>

#include <hx/fatal.h>

static const void *level;

int
main(void)
{
        if (level == NULL) {
                hx_fatal("No level data");
        }

        for (;;) {
        }
}
```

- The call masks the SH-2's interrupts, puts the screen up and never returns.
- It takes VDP2 as its own. The picture the program had is gone.
- It may be made anywhere on the first SH-2, in an interrupt handler too.
- It needs no other call first, and uses nothing of the C library.

## The screen

The program above, built at `-O2`, shows:

```
  hx fatal

  No level data






  PC   060041EA    SR   00000001
  PR   060041EA    GBR  00000000
  MACH 00000000    MACL 00000000

  R0   060041E0    R8   00000000
  R1   060041F4    R9   00000000
  R2   0600452C    R10  00000000
  R3   00000000    R11  00000000
  R4   06004CB8    R12  00000000
  R5   24FFFFFF    R13  00000000
  R6   00000000    R14  00000000
  R7   00000000    R15  060FFFFC
```

- The message has 4 lines of 36 characters. `\n` starts a line, and a longer line goes on in
  the next.
- PC and PR are where the call returns to. The link map, `build/game.map`, says which
  function holds that address.
- SR is the status register at the call, ahead of the mask.
- R15 is the stack pointer at the call. R4 is the message's address.
- The text is in the [primary font](text.md#the-primary-font), white on blue. Every program
  links that font.

## Exceptions

The SH-2's exceptions end on the same screen, with no call in the program:

```c
#include <stdint.h>

static uint32_t packet[4];

int
main(void)
{
        /* The packet as bytes, by a pointer the compiler cannot follow */
        uint8_t * volatile bytes = (uint8_t *)packet;
        uint32_t * const length = (uint32_t *)(void *)(bytes + 2);

        /* A long stored at an address that is no multiple of 4 */
        *length = 12;

        for (;;) {
        }
}
```

Built at `-O2`, it shows:

```
  hx fatal

  Address error




  VECTOR 09

  PC   060041F0    SR   00000001
  PR   060040B4    GBR  00000000
  MACH 00000000    MACL 00000000

  R0   060041E0    R8   00000000
  R1   06005096    R9   00000000
  R2   0000000C    R10  00000000
  R3   00000000    R11  00000000
  R4   060050A4    R12  00000000
  R5   24FFFFFF    R13  00000000
  R6   00000000    R14  00000000
  R7   00000000    R15  060FFFFC
```

- The registers are the ones the exception came over. R1 is the address stored at, and R2
  the 12.
- PC is past the store. The link map says which function holds it.
- R15 is the stack pointer ahead of the exception.

| Message | Vector | PC |
| --- | --- | --- |
| `Illegal instruction` | 4 | The instruction |
| `Illegal instruction in a delay slot` | 6 | Where the branch ahead of it goes |
| `Address error` | 9 | Past the instruction the SH-2 came from |
| `DMA address error` | 10 | Past the instruction the SH-2 came from |
| `No handler for this vector` | Every other but the NMI's | Past the instruction the SH-2 came from |

- The last is a trap or an interrupt that the program has given no handler.
- The NMI is the reset button, and stays the BIOS's.

## abort and main

- `abort`, of `<stdlib.h>`, ends on the screen with the message `abort` and the registers as
  they are at the call. The compiler calls it for `__builtin_trap`.
- A return from `main` ends on it with `main returned`. R0 is what `main` returned.

## A handler of your own

`hx_fatal_with` shows a vector's number and the registers of a record in place of the ones at
the call. It is for a program's own handler of an exception, which has the registers the
exception interrupted.

## More detail

- API: [`<hx/fatal.h>`](../api/fatal_8h.html), and [`<stdlib.h>`](../api/stdlib_8h.html) for
  `abort`.
- [Switches](../reference/switches.md#hx_font): `HX_FONT`, the font of the screen.
- [Checks](checks.md): a check that ends on the screen in the checked form of a build, and
  the screen's line for a stack that ran past its end.
- [The fatal error screen](../in-depth/fatal.md): what a call writes to VDP2, the screen's
  places, the entries of the vector table, a stack pointer that is no multiple of 4, and what
  goes on running behind the screen.
