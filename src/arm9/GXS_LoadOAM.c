// decomp: module=unk_autoload_0 addr=0x02336900 name=GXS_LoadOAM
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"

// Copies `size` bytes from `src` to `offset` within the sub OAM (0x07000400): by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
extern int G_0236a17c[];
void GXS_LoadOAM(int src, int offset, unsigned int size)
{
    if (G_0236a17c[0] != -1 && size > 0x30) {
        MIi_DmaCopy32(G_0236a17c[0], src, offset + 0x7000400, size, 1);
        return;
    }
    MIi_CpuCopy32(src, offset + 0x7000400, size);
}
