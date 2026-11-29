// decomp: module=unk_autoload_0 addr=0x02336b0c name=GXS_LoadBG2Scr
#include "include/nitro/gx/g2.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"

// Copies `size` bytes from `src` to `offset` within the sub BG2 screen base: by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
extern int G_0236a17c[];

void GXS_LoadBG2Scr(int src, int offset, unsigned int size)
{
    void *p = G2S_GetBG2ScrPtr();
    if (G_0236a17c[0] != -1 && size > 0x1c) {
        MIi_DmaCopy16(G_0236a17c[0], src, (int)p + offset, size, 1);
        return;
    }
    MIi_CpuCopy16(src, (int)p + offset, size);
}
