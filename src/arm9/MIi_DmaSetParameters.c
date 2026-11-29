// decomp: module=itcm addr=0x01ff81b4 name=MIi_DmaSetParameters
#include "include/nds/types.h"

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 state);

#define REG_DMA0SAD_ADDR 0x040000B0
#define REG_DMA0FILL_ADDR (REG_DMA0SAD_ADDR + 0x30)

#define DMA_MODE_NO_IRQ_LOCK 0x01
#define DMA_MODE_DUMMY_READ  0x02
#define DMA_MODE_NO_RESTORE  0x04
#define DMA_MODE_FILL32      0x10
#define DMA_MODE_FILL16      0x20

void MIi_DmaSetParameters(u32 dmaNo, u32 src, u32 dest, u32 ctrl, u32 mode)
{
    u32 irqState;
    vu32 *regs;
    u32 noLock = mode & DMA_MODE_NO_IRQ_LOCK;
    u32 dummyRead;

    if (!noLock) {
        irqState = OS_DisableInterrupts();
    }

    regs = (vu32 *)(REG_DMA0SAD_ADDR + dmaNo * 12);
    if (mode & DMA_MODE_FILL32) {
        *(vu32 *)(REG_DMA0FILL_ADDR + dmaNo * 4) = src;
        src = REG_DMA0FILL_ADDR + dmaNo * 4;
    } else if (mode & DMA_MODE_FILL16) {
        *(vu16 *)(REG_DMA0FILL_ADDR + dmaNo * 4) = src;
        src = REG_DMA0FILL_ADDR + dmaNo * 4;
    }

    regs[0] = src;
    regs[1] = dest;
    regs[2] = ctrl;

    dummyRead = mode & DMA_MODE_DUMMY_READ;
    if (dummyRead) {
        (void)*(vu32 *)REG_DMA0SAD_ADDR;
        (void)*(vu32 *)REG_DMA0SAD_ADDR;
        if (!(mode & DMA_MODE_NO_RESTORE) && dmaNo == 0) {
            regs[0] = 0;
            regs[1] = 0;
            regs[2] = 0x81400001;
        }
    }

    if (!noLock) {
        OS_RestoreInterrupts(irqState);
    }

    if (dummyRead) {
        (void)*(vu32 *)REG_DMA0SAD_ADDR;
        (void)*(vu32 *)REG_DMA0SAD_ADDR;
    }
}
