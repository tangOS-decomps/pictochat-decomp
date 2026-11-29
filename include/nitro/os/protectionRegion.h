#ifndef NITRO_OS_PROTECTIONREGION_H
#define NITRO_OS_PROTECTIONREGION_H

// NitroSDK os_protectionRegion: the ARM9 protection unit's regions.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 OS_DisableProtectionUnit(void);
u32 OS_EnableProtectionUnit(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_PROTECTIONREGION_H
