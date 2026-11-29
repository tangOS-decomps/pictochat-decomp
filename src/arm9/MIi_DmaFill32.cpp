//cpp
// decomp: module=unk_autoload_0 addr=0x023371e4 name=MIi_DmaFill32
#pragma thumb on
#include "include/gx_state.h"

extern "C" void MIi_DmaSetParameters(u32 dmaNo, u32 src, u32 dest, u32 ctrl, u32 mode);

#define REG_DMA0CNT 0x040000B0
#define DMA_BUSY    0x80000000

extern "C" void MIi_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size, BOOL dmaEnable)
{
    vu32 *dmaCnt;

    if (size == 0) {
        return;
    }
    dmaCnt = (vu32 *)(REG_DMA0CNT + (dmaNo * 3 + 2) * 4);
    while (*dmaCnt & DMA_BUSY) {
    }
    if (dmaEnable) {
        MIi_DmaSetParameters(dmaNo, data, (u32)dest, 0x85000000 | (size >> 2), 0x12);
    } else {
        MIi_DmaSetParameters(dmaNo, data, (u32)dest, 0x05000000 | (size >> 2), 0x16);
    }
    while (*dmaCnt & DMA_BUSY) {
    }
}
