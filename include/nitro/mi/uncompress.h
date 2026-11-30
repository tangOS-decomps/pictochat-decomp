#ifndef NITRO_MI_UNCOMPRESS_H
#define NITRO_MI_UNCOMPRESS_H

// NitroSDK mi/uncompress.h: the parameter blocks of the BIOS decompressors
// (the SVC_ calls in nitro/os/systemCall.h take them).

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

// BIOS read-stream callbacks for the *FromDevice decompressors.
typedef struct MIReadStreamCallbacks {
    int (*initStream)(const u8 *devicep, void *ramp, const void *paramp);
    int (*terminateStream)(const u8 *devicep);
    u8 (*readByte)(const u8 *devicep);
    u16 (*readShort)(const u8 *devicep);
    u32 (*readWord)(const u8 *devicep);
} MIReadStreamCallbacks;

typedef struct MIUnpackBitsParam {
    u16 srcNum;
    u8 srcBitNum;
    u8 destBitNum;
    u32 destOffset : 31;
    u32 destOffset0_on : 1;
} MIUnpackBitsParam;

#ifdef __cplusplus
}
#endif

#endif // NITRO_MI_UNCOMPRESS_H
