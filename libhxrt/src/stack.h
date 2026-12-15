#ifndef HX_SRC_STACK_H
#define HX_SRC_STACK_H

/* The checked form's guard word: what startup writes to the stack's lowest long, and what is
 * looked for there after. A define alone, so an assembly file can include it.
 *
 * No address of work RAM, of the cartridge or of a chip, and no small number: what a program
 * is least likely to store there by chance */
#define HX_PRIV_STACK_GUARD 0xA53C5AC3

#endif /* !HX_SRC_STACK_H */
