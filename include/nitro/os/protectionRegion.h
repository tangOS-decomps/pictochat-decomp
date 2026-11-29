#ifndef NITRO_OS_PROTECTIONREGION_H
#define NITRO_OS_PROTECTIONREGION_H

// NitroSDK os/protectionRegion: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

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
