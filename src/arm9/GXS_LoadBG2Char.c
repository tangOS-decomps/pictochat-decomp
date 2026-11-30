// decomp: module=unk_autoload_0 addr=0x02336ce8 name=GXS_LoadBG2Char
#include "include/nitro/gx/g2.h"
#include "include/gx_state.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"

// Copies `szByte` bytes from `pSrc` to `offset` within the sub BG2 character base: by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GXS_LoadBG2Char(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2S_GetBG2CharPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x30) {
        MIi_DmaCopy32(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy32(pSrc, (void *)((u32)p + offset), szByte);
}
