// decomp: module=arm7 addr=0x022c1b84 name=WlIntr_Dispatch
// flags: -O4,s -noThumb

// Wireless interrupt dispatcher. Loops while (W_IE & W_IF) at 0x04808010 has
// any pending bit set, invoking the handler for each cause in a fixed priority
// order, then sets bit 24 of the ARM7 status word at 0x0380fff8 on the way out.

#include "include/os_wram_arm7.h"

extern void WlIntr_TxStart(void);
extern void WlIntr_RxStart(void);
extern void WlIntr_PreBeacon(void);
extern void WlIntr_Beacon(void);
extern void WlIntr_PostBeacon(void);
extern void FUN_00dd506c(void);
extern void WlIntr_TxErrorCount(void);
extern void WlIntr_RxCountInc(void);
extern void WlIntr_CountOverflow(void);
extern void WlIntr_TxEnd(void);
extern void WlIntr_MpEnd(int);

void WlIntr_Dispatch(void)
{
    unsigned int pend;

    for (;;) {
        pend = *(volatile unsigned short *)0x04808010 &
               *(volatile unsigned short *)0x04808012;
        if (pend == 0) {
            break;
        }
        if (pend & 0x0080) {
            WlIntr_TxStart();
        }
        if (pend & 0x0040) {
            WlIntr_RxStart();
        }
        if (pend & 0x8000) {
            WlIntr_PreBeacon();
        }
        if (pend & 0x4000) {
            WlIntr_Beacon();
        }
        if (pend & 0x2000) {
            WlIntr_PostBeacon();
        }
        if (pend & 0x0800) {
            FUN_00dd506c();
        }
        if (pend & 0x0008) {
            WlIntr_TxErrorCount();
        }
        if (pend & 0x0004) {
            WlIntr_RxCountInc();
        }
        if (pend & 0x0001) {
            FUN_022c2518();
        }
        if (pend & 0x0030) {
            WlIntr_CountOverflow();
        }
        if (pend & 0x0002) {
            WlIntr_TxEnd();
        }
        if (pend & 0x1000) {
            WlIntr_MpEnd(1);
        }
    }

    *(unsigned int *)0x0380fff8 |= 0x01000000;
}
