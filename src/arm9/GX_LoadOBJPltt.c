// decomp: module=unk_autoload_0 addr=0x02336840 name=GX_LoadOBJPltt
#include "include/gx_state.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"

// Copies `szByte` bytes from `pSrc` to `offset` within the main OBJ palette (0x05000200): by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GX_LoadOBJPltt(const void *pSrc, u32 offset, u32 szByte)
{
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x1c) {
        MIi_DmaCopy16(GXi_DmaId, pSrc, (void *)(0x05000200 + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy16(pSrc, (void *)(0x05000200 + offset), szByte);
}
