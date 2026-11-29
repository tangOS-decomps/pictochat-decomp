#ifndef CARD_COMMON_H
#define CARD_COMMON_H

// State of the CARD library on the ARM9: the shared command block it posts
// to the ARM7, the lock bookkeeping, and the worker thread that runs requests.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OS_LOCK_ID_ERROR (-3)

typedef struct CARDiCommon {
    void *cmd;              // 0x00 command block shared with the ARM7 (G_023c0b40)
    u32 initialized;        // 0x04
    u32 unk_08;
    s32 unk_0c;
    s32 unk_10;
    s32 lockOwner;          // 0x14
    u32 lockRef;            // 0x18
    u32 unk_1c;
    u32 unk_20;
    u32 unk_24;
} CARDiCommon;

extern CARDiCommon G_023c0ba0;
#define CARDi_COMMON ((CARDiCommon *)&G_023c0ba0)
extern u32 G_023c0b34;      // set by CARD_Enable

void CARD_Enable(u32 enable);

#ifdef __cplusplus
}
#endif

#endif // CARD_COMMON_H
