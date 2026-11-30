# The fatal error screen

What `hx_fatal` and `hx_fatal_with` do between the call and the screen.
[Fatal errors](../guides/fatal.md) is the short form.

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
| 8 | `VECTOR` and the vector's low 8 bits as 2 digits, for `hx_fatal_with` alone |
| 10 | PC and SR |
| 11 | PR and GBR |
| 12 | MACH and MACL |
| 14 to 21 | R0 to R7 on the left, R8 to R15 on the right |

| Columns | What |
| --- | --- |
| 2 to 37 | The message |
| 2 and 19 | A register's name |
| 7 to 14 and 24 to 31 | Its number, 8 hexadecimal digits |
| 2 to 7, then 9 and 10 | `VECTOR`, then its 2 digits |

## What goes on running

The call stops the CPU it is made on, and nothing else.

- The SH-2's mask does not hold back the NMI.
- DMA under way, the SCU's DSP and the sound CPU are left as they are.
- The second SH-2 runs on. A call made on the second SH-2 stops that one alone.
- The system clock is left as it is. On its setting for 352 pixels the picture is what the
  chip gives for a width of 320 there.
