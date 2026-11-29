#ifndef NITRO_MI_MEMORY_H
#define NITRO_MI_MEMORY_H

// NitroSDK mi/memory: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void MI_CpuCopy8(const void *src, void *dest, u32 size);
void MI_CpuFill8(void *dest, u8 data, u32 size);
void MI_Init(void);
void MIi_CpuClear16(u16 data, void *destp, u32 size);
void MIi_CpuClear32(u32 data, void *destp, u32 size);
void MIi_CpuClearFast(u32 data, void *dest, u32 size);
void MIi_CpuCopy16(const void *srcp, void *destp, u32 size);
void MIi_CpuCopy32(const void *src, void *dest, u32 size);
void MIi_CpuCopyFast(const void *src, void *dest, u32 size);
void MIi_UncompressBackward(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_MI_MEMORY_H
