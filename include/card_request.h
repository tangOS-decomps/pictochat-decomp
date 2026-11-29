#ifndef CARD_REQUEST_H
#define CARD_REQUEST_H

// The part of the CARD library's common state (cardi_common) that follows
// the fields in card_common.h: the current request and the thread that
// waits for the ARM7 to acknowledge it.

#include "include/card_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CARD_STAT_INIT 0x0001
#define CARD_STAT_WAITFOR7ACK 0x0020    // a command was sent, the ARM7 has not answered

typedef struct CARDiCommonRequest {
    CARDiCommon common;
    u32 src;                // 0x4fc
    u32 dst;                // 0x500
    u32 len;                // 0x504
    u32 dma;                // 0x508: DMA channel, -1 for CPU copies
    u32 unk_50c;
    u32 unk_510;
    u32 unk_514;
    u32 unk_518;
    OSThread *curThread;    // 0x51c: thread waiting for the ARM7's answer
} CARDiCommonRequest;

#define CARDi_REQUEST ((CARDiCommonRequest *)&G_023c0ba0)

#ifdef __cplusplus
}
#endif

#endif // CARD_REQUEST_H
