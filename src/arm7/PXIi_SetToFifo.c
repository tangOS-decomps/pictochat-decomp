// decomp: module=arm7 addr=0x022c7428 name=PXIi_SetToFifo
// flags: -O4,s
#include "include/nitro/pxi/fifo.h"

// Pushes one word into the send FIFO. Returns 0, -1 on a FIFO error, -2 when full.

#pragma thumb on

extern int FUN_022c6f28(void);
extern void FUN_022c6f34(int state);

#define REG_PXI_SUBP_FIFO_CNT   (*(volatile unsigned short *)0x04000184)
#define REG_PXI_SEND_FIFO       (*(volatile unsigned int *)0x04000188)

int PXIi_SetToFifo(unsigned int data)
{
    int e;

    if (REG_PXI_SUBP_FIFO_CNT & 0x4000) {
        REG_PXI_SUBP_FIFO_CNT |= 0xc000;
        return -1;
    }
    e = FUN_022c6f28();
    if (REG_PXI_SUBP_FIFO_CNT & 2) {
        FUN_022c6f34(e);
        return -2;
    }
    REG_PXI_SEND_FIFO = data;
    FUN_022c6f34(e);
    return 0;
}
