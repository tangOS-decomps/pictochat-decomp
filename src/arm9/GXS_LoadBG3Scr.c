// decomp: module=unk_autoload_0 addr=0x02336b94 name=GXS_LoadBG3Scr
#include "include/nitro/gx/g2.h"
#include "include/gx_state.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"

// Copies `szByte` bytes from `pSrc` to `offset` within the sub BG3 screen base: by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GXS_LoadBG3Scr(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2S_GetBG3ScrPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x1c) {
        MIi_DmaCopy16(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy16(pSrc, (void *)((u32)p + offset), szByte);
}
