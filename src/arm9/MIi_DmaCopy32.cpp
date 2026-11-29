//cpp
// decomp: module=unk_autoload_0 addr=0x02337240 name=MIi_DmaCopy32
#pragma thumb on
#include "include/game_common.h"

extern "C" void MIi_DmaSetParameters(u32 dmaNo, u32 src, u32 dest, u32 ctrl, u32 mode);
extern "C" void MIi_CheckDma0SourceAddress(u32 dmaNo, u32 src, u32 size, u32 dir);

#define REG_DMA0CNT 0x040000B0
#define DMA_BUSY    0x80000000

extern "C" void MIi_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size, BOOL dmaEnable)
{
    vu32 *dmaCnt;

    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(dmaNo, (u32)src, size, 0);
    dmaCnt = (vu32 *)(REG_DMA0CNT + (dmaNo * 3 + 2) * 4);
    while (*dmaCnt & DMA_BUSY) {
    }
    if (dmaEnable) {
        MIi_DmaSetParameters(dmaNo, (u32)src, (u32)dest, 0x84000000 | (size >> 2), 2);
    } else {
        MIi_DmaSetParameters(dmaNo, (u32)src, (u32)dest, 0x04000000 | (size >> 2), 6);
    }
    while (*dmaCnt & DMA_BUSY) {
    }
}
