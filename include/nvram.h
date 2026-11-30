#ifndef NVRAM_H
#define NVRAM_H

// NVRAM access through the ARM7: commands go out on PXI tag 4 and the ARM7
// answers with one word per command.

#include "include/game_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define NVRAM_PXI_TAG 4

typedef struct NvramState {
    u16 result;             // 0x00: low byte of the reply, 0xff on a PXI error
    u16 nextCount;          // 0x02: save count for the next user info write
    u32 done;               // 0x04: set when the reply arrived
} NvramState;

extern NvramState G_023be404;
#define nvramState G_023be404

u16 Nvram_OnPxiReply(int tag, u32 data, BOOL err);

#ifdef __cplusplus
}
#endif

#endif // NVRAM_H
