# The fatal error screen

What `hx_fatal` and `hx_fatal_with` do between the call and the screen, and how an exception
comes to it. [Fatal errors](../guides/fatal.md) is the short form.

## What a call does

1. `hx_fatal` puts SR and PR on the stack, ahead of all else.
2. Both calls mask the SH-2's interrupts: SR's mask goes to 15.
3. `hx_fatal` puts the other registers on the stack, below the two. The stack then holds the
   record that `hx_fatal_with` is given by its caller, 92 bytes.
4. The display goes off, and every VDP2 register a program writes is written, most with the
   value a reset leaves there. Nothing the program had set is left on.
5. VRAM and the colour RAM are written: the back screen's colour, the font's glyphs as cells,
   the page of pattern names with the text in it.
6. NBG0 is set up and shown.
7. The display goes on in a vertical blank, at 320 by 224 with a black border.
8. The call loops.

The screen is written by code of its own, in `libhxrt/src/fatal.c`. It calls nothing: no C
library, none of the compiler's own routines, no other part of the SDK. It reads the primary
font and writes the chip through the [register maps](../guides/registers.md).

`hx_fatal` runs on the stack it is called on, and takes under 256 bytes of it, the record
among them.

`abort` and a return from `main` make the record as `hx_fatal` does, with a message of their
own. Neither takes a register for it: R4 on the screen is the caller's, and for `main` R0 is
what it returned.

A failed [`hx_check`](../guides/checks.md) is a call of `hx_fatal`, with
`Check failed at <file>:<line>` as its message's first line and the registers as they are at
that call.

A failed [`hx_check_argument`](../guides/checks.md#what-a-function-is-given) reaches
`hx_fatal` by a jump, with PR set to where the function that made the check returns to. The
record takes PC from PR, so both are that address.

The SDK's own checks reach it the same way, each from where its place is still known:

- A C function of an archive hands on its return address, as `hx_check_argument` does.
- An assembly function checks where PR is still the caller's: at its entry, or further in
  when it makes no call, as `hx_mat_project` checks its pixels.
- A function of a header is expanded in place and has no return of its own. Its failed check
  is a call, and that call's own PR is the place: an address in the function of the program
  that made the call. The checked form marks these functions `always_inline`, so that holds
  without optimisation and at `-Os` too, where the compiler would keep a copy of one. A call
  through a pointer to one is a call of such a copy, and its place is in the copy.

## The vector table's entries

Startup puts an entry on every vector from 4 to 127 of the first SH-2's table, but the NMI's
(`libhxrt/src/exception.sx`). The table is the one VBR points at, the BIOS's own.

1. The SH-2 has put SR and PC on the stack.
2. The entry puts the other registers below them, the vector's number first and R0 last. The
   stack then holds the record, with no copy.
3. R15 in the record is the stack pointer ahead of the SH-2's two stores.
4. SR's mask goes to 15. An exception leaves it as it was.
5. The screen is shown, with a message for the vector.

| Vector | What | Message |
| --- | --- | --- |
| 4 | General illegal instruction | `Illegal instruction` |
| 6 | Slot illegal instruction | `Illegal instruction in a delay slot` |
| 9 | CPU address error | `Address error` |
| 10 | DMA address error | `DMA address error` |
| 11 | NMI | None: the BIOS's entry stays, the reset button |
| Every other | Traps, interrupts, the vectors the SH-2 keeps to itself | `No handler for this vector` |

- An entry is 6 bytes. All of them, with the code they share, take under 1 kbyte of the
  program.
- Every program holds them, so every program holds the screen and the primary font as well:
  about 3.8 kbytes in all.
- A program's own handler goes on a vector in place of the entry.
- The BIOS's stubs for the SCU's interrupts are among the entries replaced. A routine given to
  the BIOS's `SYS_SETUINT` is not reached.
- The second SH-2's table is left as it is.

### A stack pointer that is no multiple of 4

The SH-2 stores SR and PC as longs. With R15 no multiple of 4 those two stores are address
errors themselves, whatever the exception was, and the SH-2 goes on to the address error's
vector once they are done (SH7604 Hardware Manual, section 4.8.3).

- The address error's entry stores R0 below R15 a byte at a time, which is an address error at
  no address. With R0 free it masks the interrupts, reads R15's low two bits, and builds the
  record from the multiple of 4 below R15.
- R15 is a stack pointer all through the entry. An interrupt that comes ahead of the mask
  stores at it, and comes to the entry again.
- The message has two more lines: `R15 is no multiple of 4` and
  `PC and SR are not to be trusted`.
- R15 on the screen has its low bits. It is the stack pointer ahead of the address error's
  two stores: 8 below the one at an exception that came first.
- PC and SR are what the memory holds at the stack pointer with its low bits cleared. The
  manual has what the SH-2 stores there undefined.

> [!NOTE]
> What a console stores there is unknown. Beetle Saturn stores SR and PC, as for an exception
> on a stack pointer that is a multiple of 4.

### An exception with the screen under way

The screen's code can come to an exception itself: where the program has written over it, for
one. A second screen would come to it again.

- A byte says the screen is under way. It is set when the screen starts, and never cleared.
- An entry that finds it set shows no text: VDP2's registers are written as for the screen,
  and the back screen alone is shown, in red.

## VDP2

| Where | What |
| --- | --- |
| VRAM `0x0000` | The page of pattern names, 64 by 64 of one word each |
| VRAM `0x2000` | The back screen's colour, one word |
| VRAM `0x4000` | An empty cell, then the primary font's glyphs as cells of 32 bytes: 256 at most |
| Colour 1 | White, for the message and the numbers |
| Colour 17 | A paler blue, for the screen's own words |

- NBG0 is cells of 8 by 8 dots in 16 colours, with pattern names of one word, at priority 1.
- VRAM's first half gives NBG0 its two reads, in timings T0 and T1.
- No other screen and no sprite shows.
- A glyph's cell is its place in the font plus one. A code the font does not hold shows the
  font's fallback glyph, or the empty cell where the fallback is none of the glyphs with a
  cell.
- A primary font that is not 8 by 8 dots gives no cell. NBG0 is then left off, and the screen
  is blue.

The chip asks for the display to go on in a vertical blank. With the display off it may
report a blank on every line, and the call then writes at once. Where the chip reports no
blank at all, the call writes after a count of reads, some frames long, so it does not hang.

## The screen's places

40 columns by 28 lines, counted from 0:

| Line | What |
| --- | --- |
| 1 | `hx fatal` |
| 3 to 6 | The message |
| 8 | `VECTOR` and the vector's low 8 bits as 2 digits, for `hx_fatal_with` and for an exception |
| 10 | PC and SR |
| 11 | PR and GBR |
| 12 | MACH and MACL |
| 14 to 21 | R0 to R7 on the left, R8 to R15 on the right |
| 23 | `The stack ran past its end`, in the checked form with the stack's guard word gone |

| Columns | What |
| --- | --- |
| 2 to 37 | The message |
| 2 and 19 | A register's name |
| 7 to 14 and 24 to 31 | Its number, 8 hexadecimal digits |
| 2 to 7, then 9 and 10 | `VECTOR`, then its 2 digits |

## The line about the stack

In the [checked form](../guides/checks.md#the-stack) the stack's lowest long is a guard word
that startup writes. The screen reads it on every way in: a call, `abort`, a return from
`main`, an exception.

- With another value there, line 23 says `The stack ran past its end`, whatever the message
  is. An error that follows a stack run past its end is often not about the stack by its
  own message.
- With the word as startup wrote it, the line is empty.
- The plain form has no guard word and no such line.
- The call's own frames are on the same stack. Made with the stack pointer near the stack's
  end, it can be the call itself that writes over the word.

## What goes on running

The call stops the CPU it is made on, and nothing else.

- The SH-2's mask does not hold back the NMI.
- DMA under way, the SCU's DSP and the sound CPU are left as they are.
- The second SH-2 runs on. A call made on the second SH-2 stops that one alone.
- The system clock is left as it is. On its setting for 352 pixels the picture is what the
  chip gives for a width of 320 there.
