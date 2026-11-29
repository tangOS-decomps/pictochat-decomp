#ifndef NITRO_OS_CACHE_H
#define NITRO_OS_CACHE_H

// NitroSDK os/cache: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void DC_FlushAll(void);
void DC_FlushRange(const void *startAddr, u32 nBytes);
void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void DC_WaitWriteBufferEmpty(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_CACHE_H
