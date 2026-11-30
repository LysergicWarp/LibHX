#ifndef HX_HW_SH2_INTC_H
#define HX_HW_SH2_INTC_H

#include <hx/hw/map.h>

/** @file
 * The SH-2's interrupt controller: a priority level for each on-chip module, a vector number for
 * each of their interrupts, the NMI's edge, and where an IRL interrupt's vector number comes from.
 *
 * Every register is 16 bits, read and written as 16 or 8. A long access is an address error.
 *
 * The registers sit in two places: IPRB and VCRA to VCRD from FFFFFE60, ICR, IPRA and VCRWDT
 * from FFFFFEE0. The struct spans both, and what lies between is other modules' registers.
 *
 * A level is 0 to 15, and 0 masks the module's interrupts. A vector number is 0 to 127: the
 * handler's address is read at VBR plus 4 times the number. A reserved bit reads 0 and is written
 * 0.
 *
 * The vector registers of the divide unit and the DMA controller sit among their modules' own
 * registers: VCRDIV in the divide unit's map, VCRDMA0 and VCRDMA1 with the DMA controller's. */

/* The levels of the SCI and the FRT */
#define SH2_IPRB 0xFFFFFE60

/* The vector numbers: of the SCI's receive error and receive data full, its transmit data empty
 * and transmit end, of the FRT's input capture and output compare, its overflow */
#define SH2_VCRA 0xFFFFFE62
#define SH2_VCRB 0xFFFFFE64
#define SH2_VCRC 0xFFFFFE66
#define SH2_VCRD 0xFFFFFE68

/* The NMI's pin and edge, and the IRL's vector mode. Not the FRT's input capture register, which
 * is SH2_ICRH and SH2_ICRL */
#define SH2_ICR 0xFFFFFEE0

/* The levels of the divide unit, the DMA controller and the watchdog timer */
#define SH2_IPRA 0xFFFFFEE2

/* The vector numbers of the watchdog timer's interval interrupt and the bus state controller's
 * compare match */
#define SH2_VCRWDT 0xFFFFFEE4

/* The DMA controller's two channels share a level, channel 0 first when both ask. The watchdog
 * timer shares its level with the bus state controller's compare match, the watchdog first */
#define SH2_IPRA_DIVUIP 0xF000
#define SH2_IPRA_DMACIP 0x0F00
#define SH2_IPRA_WDTIP 0x00F0

/* A module's interrupts share its level. When two ask at once, the SCI takes receive error, then
 * receive data full, transmit data empty, transmit end. The FRT takes input capture, then output
 * compare, overflow */
#define SH2_IPRB_SCIIP 0xF000
#define SH2_IPRB_FRTIP 0x0F00

#define SH2_VCRA_SERV 0x7F00
#define SH2_VCRA_SRXV 0x007F

#define SH2_VCRB_STXV 0x7F00
#define SH2_VCRB_STEV 0x007F

#define SH2_VCRC_FICV 0x7F00
#define SH2_VCRC_FOCV 0x007F

#define SH2_VCRD_FOVV 0x7F00

#define SH2_VCRWDT_WITV 0x7F00
#define SH2_VCRWDT_BCMV 0x007F

/* NMIL is the NMI pin's level, read alone. NMIE takes the NMI on the pin's rising edge, as 0 on
 * its falling one. VECMD has an IRL interrupt's vector number read from the data bus, given by
 * what raised it. As 0 the CPU picks it by the level, 64 to 71 */
#define SH2_ICR_NMIL 0x8000
#define SH2_ICR_NMIE 0x0100
#define SH2_ICR_VECMD 0x0001

#ifndef __ASSEMBLER__

struct sh2_intc {
        uint16_t iprb;
        uint16_t vcra;
        uint16_t vcrb;
        uint16_t vcrc;
        uint16_t vcrd;
        /* Other modules' registers, never reached through this struct */
        uint16_t unused_6a[59];
        uint16_t icr;
        uint16_t ipra;
        uint16_t vcrwdt;
};

#define SH2_INTC ((volatile struct sh2_intc *)SH2_IPRB)

HX_MAP_AT(struct sh2_intc, iprb, SH2_IPRB, SH2_IPRB);
HX_MAP_AT(struct sh2_intc, vcra, SH2_IPRB, SH2_VCRA);
HX_MAP_AT(struct sh2_intc, vcrb, SH2_IPRB, SH2_VCRB);
HX_MAP_AT(struct sh2_intc, vcrc, SH2_IPRB, SH2_VCRC);
HX_MAP_AT(struct sh2_intc, vcrd, SH2_IPRB, SH2_VCRD);
HX_MAP_AT(struct sh2_intc, icr, SH2_IPRB, SH2_ICR);
HX_MAP_AT(struct sh2_intc, ipra, SH2_IPRB, SH2_IPRA);
HX_MAP_AT(struct sh2_intc, vcrwdt, SH2_IPRB, SH2_VCRWDT);

#endif /* !__ASSEMBLER__ */

#endif /* !HX_HW_SH2_INTC_H */
