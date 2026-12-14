#ifndef HX_SRC_VECTORS_H
#define HX_SRC_VECTORS_H

/* The SH-2's vectors by number, for the entries startup puts in the vector table. Defines
 * alone, so an assembly file can include it */

/* The exceptions the fatal error screen has a message for */
#define HX_VECTOR_ILLEGAL       4
#define HX_VECTOR_SLOT_ILLEGAL  6
#define HX_VECTOR_ADDRESS       9
#define HX_VECTOR_DMA_ADDRESS   10

/* On the first SH-2 the reset button. Its entry stays the BIOS's */
#define HX_VECTOR_NMI           11

/* The first vector past the two resets', and the last of the BIOS's table */
#define HX_VECTOR_FIRST         4
#define HX_VECTOR_LAST          127

#endif /* !HX_SRC_VECTORS_H */
