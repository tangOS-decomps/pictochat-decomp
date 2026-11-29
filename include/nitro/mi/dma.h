#ifndef NITRO_MI_DMA_H
#define NITRO_MI_DMA_H

// NitroSDK mi_dma: copies and fills through the four DMA channels.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void MI_StopAllDma(void);
void MI_StopDma(u32 dmaNo);
void MI_WaitDma(u32 dmaNo);
void MIi_CheckDma0SourceAddress(u32 dmaNo, u32 src, u32 size, u32 dir);
void MIi_DmaCopy16(u32 dmaNo, const void *src, void *dest, u32 size, BOOL dmaEnable);
void MIi_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size, BOOL dmaEnable);
void MIi_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size, BOOL dmaEnable);
void MIi_DmaSetParameters(u32 dmaNo, u32 src, u32 dest, u32 ctrl, u32 mode);

#ifdef __cplusplus
}
#endif

#endif // NITRO_MI_DMA_H
