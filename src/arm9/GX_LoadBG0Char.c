// decomp: module=unk_autoload_0 addr=0x02336bd8 name=GX_LoadBG0Char
#include "include/nitro/gx/g2.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"

// Copies `size` bytes from `src` to `offset` within the main BG0 character base: by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
extern int G_0236a17c[];

void GX_LoadBG0Char(int src, int offset, unsigned int size)
{
    void *p = G2_GetBG0CharPtr();
    if (G_0236a17c[0] != -1 && size > 0x30) {
        MIi_DmaCopy32(G_0236a17c[0], src, (int)p + offset, size, 1);
        return;
    }
    MIi_CpuCopy32(src, (int)p + offset, size);
}
