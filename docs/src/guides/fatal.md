# Fatal errors

`hx_fatal` ends a program on a screen of text: a message, and the SH-2's registers as they
are at the call.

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






  PC   0600418E    SR   00000000
  PR   0600418E    GBR  00000000
  MACH 00000000    MACL 00000000

  R0   06004184    R8   00000000
  R1   06004198    R9   00000000
  R2   00200000    R10  00000000
  R3   06004B04    R11  00000000
  R4   0600479C    R12  00000000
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
- The text is in the [primary font](text.md#the-primary-font), white on blue. A program that
  calls `hx_fatal` links that font.

`hx_fatal_with` shows a vector's number and the registers of a record in place of the ones at
the call. It is for an exception's handler, which has the registers the exception interrupted.

> [!NOTE]
> hx does not send the SH-2's exceptions to this screen yet.

## More detail

- API: [`<hx/fatal.h>`](../api/fatal_8h.html).
- [Switches](../reference/switches.md#hx_font): `HX_FONT`, the font of the screen.
- [The fatal error screen](../in-depth/fatal.md): what a call writes to VDP2, the screen's
  places, and what goes on running behind it.
