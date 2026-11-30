// flags: -O4,p
#include "include/nitro/mi/dma.h"
#include "include/nitro/os/interrupt.h"
#include "include/nds/types.h"
#include "include/nitro/os/system.h"

void MI_WaitDma(u32 dmaNo) {
  u32 enabled = OS_DisableInterrupts();
  u32 offset = dmaNo * 12;
  unsigned int mask = 0x80000000;
  volatile unsigned int *status = (volatile unsigned int *)0x040000b8;
  while (*(volatile unsigned int *)((unsigned int)status + offset) & mask) {}
  if (dmaNo == 0) {
    volatile unsigned int *regs = (volatile unsigned int *)(0x040000b0 + offset);
    regs[0] = 0; regs[1] = 0; regs[2] = 0x81400001;
  }
  OS_RestoreInterrupts(enabled);
}

#pragma push
#pragma thumb on

void MI_StopDma(u32 dmaNo)
{
    u32 enabled = OS_DisableInterrupts();
    vu32 *dmaCnt = (vu32 *)(0x040000B8 + dmaNo * 12);

    *dmaCnt &= ~0x3A000000;
    *dmaCnt &= ~0x80000000;
    {
        s32 dummy = *dmaCnt;
    }
    {
        s32 dummy = *dmaCnt;
    }
    if (dmaNo == 0) {
        vu32 *regs = (vu32 *)(0x040000B0 + dmaNo * 12);
        regs[0] = 0;
        regs[1] = 0;
        regs[2] = 0x81400001;
    }
    OS_RestoreInterrupts(enabled);
}
#pragma pop

#pragma push
// Calls MI_StopDma for channels 0 through 3.

#pragma thumb on
void MI_StopAllDma(void)
{
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
}
#pragma pop

#pragma push
#pragma thumb on

void MIi_CheckDma0SourceAddress(u32 dmaNo, u32 src, u32 size, u32 dir)
{
    if (dmaNo == 0) {
        u32 start = src & 0xff000000;
        u32 end;

        switch (dir) {
        case 0:
            src += size;
            break;
        case 0x00800000:
            src -= size;
            break;
        }
        end = src & 0xff000000;
        if (start == 0x04000000 || start >= 0x08000000 || end == 0x04000000 || end >= 0x08000000) {
            OSi_TerminateAfterExitHook();
        }
    }
}
#pragma pop
