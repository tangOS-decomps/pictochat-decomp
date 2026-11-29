// decomp: module=arm7 addr=0x022c6ee8 name=MI_WaitDma
// flags: -O4,s
#include "include/nitro/mi/dma.h"

// Waits for a DMA channel to finish. Channel 0 is then loaded with a harmless
// dummy transfer.

#pragma thumb on

extern int FUN_022c6f28(void);          /* veneer to OS_DisableInterrupts */
extern void FUN_022c6f34(int state);     /* veneer to OS_RestoreInterrupts */

#define REG_DMA0SAD_ADDR 0x040000b0

void MI_WaitDma(u32 dmaNo)
{
    int e = FUN_022c6f28();
    unsigned int off = dmaNo * 12;
    volatile unsigned int *cnt = (volatile unsigned int *)(off + (REG_DMA0SAD_ADDR + 8));

    while (*cnt & 0x80000000) {
    }
    if (dmaNo == 0) {
        volatile unsigned int *p = (volatile unsigned int *)(off + REG_DMA0SAD_ADDR);
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x81400001;
    }
    FUN_022c6f34(e);
}
