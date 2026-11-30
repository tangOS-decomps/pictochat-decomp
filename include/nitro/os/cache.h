#ifndef NITRO_OS_CACHE_H
#define NITRO_OS_CACHE_H

// NitroSDK os_cache: ARM9 data and instruction cache store, flush and
// invalidate.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void DC_FlushAll(void);
void DC_FlushRange(const void *startAddr, u32 nBytes);
void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_StoreRange(const void *startAddr, u32 nBytes);
void DC_WaitWriteBufferEmpty(void);

void DC_StoreAll(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_CACHE_H
