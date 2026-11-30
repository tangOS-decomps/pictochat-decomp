// flags: -O4,p
#include "include/card_common.h"
#include "include/nitro/card/card.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/os/interrupt.h"
#include "include/card_pullout.h"
#include "include/nitro/os/thread.h"

// Marks the card bus as owned by nobody.
void CARDi_ResetLockOwner(void)
{
    CARDiCommon *cmn = CARDi_COMMON;

    cmn->lockOwner = OS_LOCK_ID_ERROR;
    cmn->lockRef = 0;
    cmn->unk_24 = 0;
    cmn->unk_20 = 0;
    cmn->unk_1c = 0;
}

#pragma push
typedef struct CARDiCommandBlock {
    u8 data[0x60];
} CARDiCommandBlock;

extern CARDiCommandBlock G_023c0b40;

// The CARD library was built with these optimizer settings.
#pragma opt_common_subs off
#pragma opt_propagation off

// Points the shared command block at its buffer, clears and flushes it, then
// installs the PXI receive handler for the card tag.
void CARDi_InitCommand(void)
{
    CARDiCommon *cmn = CARDi_COMMON;

    cmn->cmd = (CARDiCommandArg *)&G_023c0b40;
    MIi_CpuClearFast(0, &G_023c0b40, sizeof(G_023c0b40));
    DC_FlushRange(&G_023c0b40, sizeof(G_023c0b40));
    PXI_SetFifoRecvCallback(0xb, CARDi_OnFifoRecv);
}
#pragma pop

// Tells every registered listener about a card event. A listener may remove
// itself from the list from inside its callback.
void CARDi_NotifyEvent(u32 event, void *arg)
{
    u32 enabled = OS_DisableInterrupts();
    // The ROM holds two pool words for the list head; the literal address
    // produces the second one.
    CARDEventListener **link = (CARDEventListener **)0x023c10c0;
    CARDEventListener *node;

    for (node = CARDi_EventListeners; node != NULL; node = *link) {
        if (node->callback != NULL)
            node->callback(node->userdata, event, arg);
        if (*link == node)
            link = &(*link)->next;
    }
    OS_RestoreInterrupts(enabled);
}

// Runs a card task, either on the worker thread (async) or right here.
BOOL CARDi_ExecuteOldTypeTask(CARDiTaskFunc task, BOOL async)
{
    CARDiCommon *cmn = CARDi_COMMON;

    if (async) {
        OS_SetThreadPriority(&cmn->thread, cmn->priority);
        cmn->task = task;
        cmn->flag |= CARD_STAT_TASK;
        OS_WakeupThreadDirect(&cmn->thread);
    } else {
        task(cmn);
        CARDi_EndTask(cmn);
    }
    return async ? TRUE : cmn->cmd->result == 0;
}
