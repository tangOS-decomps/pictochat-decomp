#ifndef OS_PROTECTION_REGION_H
#define OS_PROTECTION_REGION_H

// NitroSDK os_protectionRegion.c: the eight MPU protection regions (CP15 c6)
// and their cache / write buffer / access permission bits.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HW_C6_PR_ENABLE 1
#define HW_C6_PR_SIZE_4KB 0x16      // size field of a 4KB region
#define HW_C6_PR_4KB_BASE_MASK 0xfffff000

// One setter per region (each a single mcr), indexed by region number.
extern void (*G_02369e08[8])(u32 param);
#define OSi_SetPRParamTable G_02369e08

void OS_EnableICacheForProtectionRegion(u32 flags);
void OS_DisableICacheForProtectionRegion(u32 flags);
void OS_EnableDCacheForProtectionRegion(u32 flags);
void OS_DisableDCacheForProtectionRegion(u32 flags);
void OS_SetDPermissionsForProtectionRegion(u32 clearBits, u32 setBits);
void OS_EnableWriteBufferForProtectionRegion(u32 flags);
void OS_DisableWriteBufferForProtectionRegion(u32 flags);
void OS_SetProtectionRegionParam(int regionNo, u32 param);
void OS_SetProtectionRegionEx(int regionNo, u32 address, u32 sizeDef);

#ifdef __cplusplus
}
#endif

#endif // OS_PROTECTION_REGION_H
