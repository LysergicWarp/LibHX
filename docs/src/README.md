# LibHX

hx is a Sega Saturn SDK in C, with SH-2 assembly on its hot paths. It is in early development.
The math library, the runtime's startup with the RAM cartridge, its fatal error screen with
the SH-2's exceptions sent to it, a checked form of the build, the C library's memory
functions and `abort`, VDP2's start with its back screen and tile screens, and text on a tile
screen are the code so far.

## Libraries

Each library depends only on those below it. `libhx2d` and `libhxio` sit side by side, as do
`libhxrt` and `libhxmath`: neither of a pair depends on the other. The one exception is the
[checked form](guides/checks.md) of libhxmath, whose failed checks end in libhxrt.

| Library | Contents | State |
| --- | --- | --- |
| `libhx3d` | 3D pipeline | Planned |
| [`libhx2d`](guides/text.md) | 2D helpers: sprites, tile maps, text | In progress |
| `libhxio` | Files on disc, loading and decompression | Planned |
| [`lib315`](guides/vdp2.md) | Drivers for Sega's chips: VDP1, VDP2, SCU, SMPC, sound, CD block, MPEG card | In progress |
| [`libhxrt`](guides/memory.md) | Runtime: startup, interrupts, DMA, memory, the second SH-2, the C library | In progress |
| [`libhxmath`](guides/math.md) | Fixed point, trig, vectors, matrices | In progress |

The [register maps](guides/registers.md) the libraries share are headers with no archive, under
`hw/`. The SDK's [fonts](guides/text.md#the-primary-font) are under `fonts/`, in no library.

## How these pages are laid out

- Getting started: from a clone to a disc image, in three pages. Begin with
  [Setting up](start/setup.md).
- Guides: one topic a page, code first.
- Reference: the [switches](reference/switches.md) a program may toggle, every setting and
  option, and the [API](reference/api.md).
- In depth: how the SDK works underneath. No guide needs it read first.

A guide ends with links to its reference and in-depth pages.
