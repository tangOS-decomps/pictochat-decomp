// decomp: module=unk_autoload_0 addr=0x023322a8 name=CARD_Init
#include "include/card_common.h"

#define CARD_STAT_INIT 0x0001
#define CARD_THREAD_PRIORITY_DEFAULT 4
#define OS_BOOTTYPE_ROM 1

// The request fields that follow the shared part of CARDiCommon.
typedef struct CARDiCommonRequest {
    CARDiCommon common;
    u32 src;                // 0x4fc
    u32 dst;                // 0x500
    u32 len;                // 0x504
    u32 dma;                // 0x508: DMA channel, -1 for CPU copies
    u32 unk_50c;
} CARDiCommonRequest;

extern u32 G_023c10d0;

u32 OS_GetBootType(void);
void FUN_02337584(const void *src, void *dst, u32 size);    // MI_CpuCopy8
void CARDi_ResetLockOwner(void);
void FUN_0233245c(void *arg);                               // CARD task thread
void FUN_02332394(void);
void CARDi_InitRomReadFunc(void);
void FUN_02332670(void);

// One-time setup of the CARD library: request state, lock owner, the worker
// thread and the PXI handlers.
void CARD_Init(void)
{
    CARDiCommonRequest *cmn = (CARDiCommonRequest *)CARDi_COMMON;

    if (cmn->common.flag)
        return;
    cmn->common.flag = CARD_STAT_INIT;

    // Keep a copy of the ROM header from the boot card.
    if (OS_GetBootType() == OS_BOOTTYPE_ROM)
        FUN_02337584((void *)0x02fffe00, (void *)0x02fffa80, 0x160);

    cmn->src = 0;
    cmn->dst = 0;
    cmn->len = 0;
    cmn->dma = (u32)-1;
    cmn->unk_50c = 0;
    cmn->common.unk_0c = -1;
    G_023c10d0 = 0;
    cmn->common.unk_10 = -1;
    cmn->common.priority = CARD_THREAD_PRIORITY_DEFAULT;
    CARDi_ResetLockOwner();

    cmn->common.callback = NULL;
    cmn->common.callbackArg = NULL;
    cmn->common.busyQueue.head = cmn->common.busyQueue.tail = NULL;

    OS_CreateThread(&cmn->common.thread, FUN_0233245c, NULL,
                    cmn->common.threadStack + sizeof(cmn->common.threadStack),
                    sizeof(cmn->common.threadStack), cmn->common.priority);
    OS_WakeupThreadDirect(&cmn->common.thread);

    FUN_02332394();
    CARDi_InitRomReadFunc();
    if (OS_GetBootType() == OS_BOOTTYPE_ROM)
        CARD_Enable(TRUE);
    FUN_02332670();
}
