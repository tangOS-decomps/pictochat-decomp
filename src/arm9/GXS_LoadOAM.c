// decomp: module=unk_autoload_0 addr=0x02336900 name=GXS_LoadOAM
#include "include/gx_state.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"

// Copies `szByte` bytes from `pSrc` to `offset` within the sub OAM (0x07000400): by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GXS_LoadOAM(const void *pSrc, u32 offset, u32 szByte)
{
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x30) {
        MIi_DmaCopy32(GXi_DmaId, pSrc, (void *)(0x07000400 + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy32(pSrc, (void *)(0x07000400 + offset), szByte);
}
