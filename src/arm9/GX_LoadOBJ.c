// decomp: module=unk_autoload_0 addr=0x02336940 name=GX_LoadOBJ
// Copies `szByte` bytes from `pSrc` to `offset` within the main OBJ character VRAM (0x06400000): by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.
#include "include/gx_state.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"

void GX_LoadOBJ(const void *pSrc, u32 offset, u32 szByte)
{
    u32 dst = 0x06400000;
    dst += offset;
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x30) {
        MIi_DmaCopy32(GXi_DmaId, pSrc, (void *)dst, szByte, TRUE);
        return;
    }
    MIi_CpuCopy32(pSrc, (void *)dst, szByte);
}
