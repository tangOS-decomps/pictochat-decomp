#ifndef NITRO_OS_PROTECTIONREGION_H
#define NITRO_OS_PROTECTIONREGION_H

// NitroSDK os_protectionRegion: the ARM9 protection unit's regions.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 OS_DisableProtectionUnit(void);
u32 OS_EnableProtectionUnit(void);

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

#endif // NITRO_OS_PROTECTIONREGION_H
