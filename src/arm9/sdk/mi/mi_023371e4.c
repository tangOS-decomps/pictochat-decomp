// flags: -O4,p
#include "include/gx_state.h"
#include "include/nitro/mi/dma.h"
#include "include/game_common.h"

#pragma push
#pragma thumb on

#define REG_DMA0CNT 0x040000B0
#define DMA_BUSY    0x80000000

void MIi_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size, BOOL dmaEnable)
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
#pragma pop

#pragma push
#pragma thumb on

void MIi_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size, BOOL dmaEnable)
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
#pragma pop

#pragma push
#pragma thumb on

void MIi_DmaCopy16(u32 dmaNo, const void *src, void *dest, u32 size, BOOL dmaEnable)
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
        MIi_DmaSetParameters(dmaNo, (u32)src, (u32)dest, 0x80000000 | (size >> 1), 2);
    } else {
        MIi_DmaSetParameters(dmaNo, (u32)src, (u32)dest, 0x00000000 | (size >> 1), 6);
    }
    while (*dmaCnt & DMA_BUSY) {
    }
}
#pragma pop
