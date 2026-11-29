// decomp: module=arm7 addr=0x022c72f0 name=PXI_InitFifo
// flags: -O4,s
#include "include/nitro/pxi/fifo.h"

// One-time PXI FIFO setup: clears the callback table, enables the FIFO and its
// receive irq, then handshakes with the ARM9 over the sync register.

#pragma thumb on

extern int FUN_022c6f28(void);
extern void FUN_022c6f34(int state);
extern void FUN_022c7388(unsigned int mask);    /* veneer to OS_ResetRequestIrqMask */
extern void FUN_022c09ec(unsigned int mask, void (*fn)(void));
extern void FUN_022c09f8(unsigned int mask);
extern void FUN_022c7394(unsigned int cycles);  /* veneer to OS_SpinWait */
extern void FUN_037fef00(void);  /* PXIi_HandlerRecvFifoNotEmpty (WRAM) */

extern unsigned short G_03805258;
extern void *G_0380525c[32];

#define REG_PXI_SUBPINTF        (*(volatile unsigned short *)0x04000180)
#define REG_PXI_SUBP_FIFO_CNT   (*(volatile unsigned short *)0x04000184)
#define OS_IE_FIFO_RECV         0x40000

void PXI_InitFifo(void)
{
    unsigned int *sysWork = (unsigned int *)0x02fffc00;
    int e = FUN_022c6f28();
    int i;

    if (G_03805258 == 0) {
        G_03805258 = 1;
        sysWork[0x38c / 4] = 0;
        for (i = 0; i < 32; i++)
            G_0380525c[i] = 0;
        REG_PXI_SUBP_FIFO_CNT = 0xc408;
        FUN_022c7388(OS_IE_FIFO_RECV);
        FUN_022c09ec(OS_IE_FIFO_RECV, FUN_037fef00);
        FUN_022c09f8(OS_IE_FIFO_RECV);
        for (i = 8; i >= 0; i--) {
            REG_PXI_SUBPINTF = (unsigned short)(i << 8);
            FUN_022c7394(1000);
            if ((REG_PXI_SUBPINTF & 15) != i)
                i = 8;
        }
    }
    FUN_022c6f34(e);
}
