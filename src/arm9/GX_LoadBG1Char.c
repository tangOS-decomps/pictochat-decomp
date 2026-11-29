// decomp: module=unk_autoload_0 addr=0x02336c1c name=GX_LoadBG1Char
#include "include/nitro/gx/g2.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"

// Copies `size` bytes from `src` to `offset` within the main BG1 character base: by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
extern int G_0236a17c[];

void GX_LoadBG1Char(int src, int offset, unsigned int size)
{
    void *p = G2_GetBG1CharPtr();
    if (G_0236a17c[0] != -1 && size > 0x30) {
        MIi_DmaCopy32(G_0236a17c[0], src, (int)p + offset, size, 1);
        return;
    }
    MIi_CpuCopy32(src, (int)p + offset, size);
}
