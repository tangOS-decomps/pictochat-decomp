// flags: -O4,p
#include "include/gx_state.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/gx/g2.h"

// Copies `szByte` bytes from `pSrc` to `offset` within the main BG palette (0x05000000): by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

void GX_LoadBGPltt(const void *pSrc, u32 offset, u32 szByte)
{
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x1c) {
        MIi_DmaCopy16(GXi_DmaId, pSrc, (void *)(0x05000000 + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy16(pSrc, (void *)(0x05000000 + offset), szByte);
}

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the sub BG palette (0x05000400): by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GXS_LoadBGPltt(const void *pSrc, u32 offset, u32 szByte)
{
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x1c) {
        MIi_DmaCopy16(GXi_DmaId, pSrc, (void *)(0x05000400 + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy16(pSrc, (void *)(0x05000400 + offset), szByte);
}
#pragma pop

#pragma push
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
#pragma pop

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the sub OBJ palette (0x05000600): by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GXS_LoadOBJPltt(const void *pSrc, u32 offset, u32 szByte)
{
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x1c) {
        MIi_DmaCopy16(GXi_DmaId, pSrc, (void *)(0x05000600 + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy16(pSrc, (void *)(0x05000600 + offset), szByte);
}
#pragma pop

// Copies `szByte` bytes from `pSrc` to `offset` within the main OAM (0x07000000): by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

void GX_LoadOAM(const void *pSrc, u32 offset, u32 szByte)
{
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x30) {
        MIi_DmaCopy32(GXi_DmaId, pSrc, (void *)(0x07000000 + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy32(pSrc, (void *)(0x07000000 + offset), szByte);
}

#pragma push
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
#pragma pop

// Copies `szByte` bytes from `pSrc` to `offset` within the main OBJ character VRAM (0x06400000): by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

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

// Copies `szByte` bytes from `pSrc` to `offset` within the sub OBJ character VRAM (0x06600000): by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

void GXS_LoadOBJ(const void *pSrc, u32 offset, u32 szByte)
{
    u32 dst = 0x06600000;
    dst += offset;
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x30) {
        MIi_DmaCopy32(GXi_DmaId, pSrc, (void *)dst, szByte, TRUE);
        return;
    }
    MIi_CpuCopy32(pSrc, (void *)dst, szByte);
}

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the main BG0 screen base: by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GX_LoadBG0Scr(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2_GetBG0ScrPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x1c) {
        MIi_DmaCopy16(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy16(pSrc, (void *)((u32)p + offset), szByte);
}
#pragma pop

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the sub BG0 screen base: by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GXS_LoadBG0Scr(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2S_GetBG0ScrPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x1c) {
        MIi_DmaCopy16(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy16(pSrc, (void *)((u32)p + offset), szByte);
}
#pragma pop

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the main BG1 screen base: by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GX_LoadBG1Scr(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2_GetBG1ScrPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x1c) {
        MIi_DmaCopy16(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy16(pSrc, (void *)((u32)p + offset), szByte);
}
#pragma pop

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the sub BG1 screen base: by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GXS_LoadBG1Scr(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2S_GetBG1ScrPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x1c) {
        MIi_DmaCopy16(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy16(pSrc, (void *)((u32)p + offset), szByte);
}
#pragma pop

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the main BG2 screen base: by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GX_LoadBG2Scr(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2_GetBG2ScrPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x1c) {
        MIi_DmaCopy16(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy16(pSrc, (void *)((u32)p + offset), szByte);
}
#pragma pop

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the sub BG2 screen base: by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GXS_LoadBG2Scr(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2S_GetBG2ScrPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x1c) {
        MIi_DmaCopy16(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy16(pSrc, (void *)((u32)p + offset), szByte);
}
#pragma pop

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the main BG3 screen base: by DMA
// (GXi_DmaId, 16-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GX_LoadBG3Scr(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2_GetBG3ScrPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x1c) {
        MIi_DmaCopy16(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy16(pSrc, (void *)((u32)p + offset), szByte);
}
#pragma pop

#pragma push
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
#pragma pop

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the main BG0 character base: by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GX_LoadBG0Char(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2_GetBG0CharPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x30) {
        MIi_DmaCopy32(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy32(pSrc, (void *)((u32)p + offset), szByte);
}
#pragma pop

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the main BG1 character base: by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GX_LoadBG1Char(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2_GetBG1CharPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x30) {
        MIi_DmaCopy32(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy32(pSrc, (void *)((u32)p + offset), szByte);
}
#pragma pop

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the sub BG1 character base: by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GXS_LoadBG1Char(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2S_GetBG1CharPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x30) {
        MIi_DmaCopy32(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy32(pSrc, (void *)((u32)p + offset), szByte);
}
#pragma pop

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the main BG2 character base: by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GX_LoadBG2Char(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2_GetBG2CharPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x30) {
        MIi_DmaCopy32(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy32(pSrc, (void *)((u32)p + offset), szByte);
}
#pragma pop

#pragma push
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
#pragma pop

#pragma push
// Copies `szByte` bytes from `pSrc` to `offset` within the sub BG3 character base: by DMA
// (GXi_DmaId, 32-bit) when a channel is set and the copy is long enough, else by CPU.

#pragma thumb on
void GXS_LoadBG3Char(const void *pSrc, u32 offset, u32 szByte)
{
    void *p = G2S_GetBG3CharPtr();
    if (GXi_DmaId != GX_DMA_NOT_USE && szByte > 0x30) {
        MIi_DmaCopy32(GXi_DmaId, pSrc, (void *)((u32)p + offset), szByte, TRUE);
        return;
    }
    MIi_CpuCopy32(pSrc, (void *)((u32)p + offset), szByte);
}
#pragma pop
