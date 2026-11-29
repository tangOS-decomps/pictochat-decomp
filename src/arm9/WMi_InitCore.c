// decomp: module=unk_autoload_0 addr=0x0232c22c name=WMi_InitCore
#include "include/wm_system.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/message.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on
/* The loops below keep their per-pass index arithmetic and entry jump in the ROM. */
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
#pragma opt_common_subs off

#define WM_SYSTEM_PORT_COUNT    16
#define WM_ARM7_CMD_BUF_COUNT   10

extern u8 G_023bd8d8[];         /* message slots for the free-buffer queue */
extern u16 G_023bd960[WM_ARM7_CMD_BUF_COUNT][WM_APIFIFO_BUF_SIZE / 2];

void WmClearFifoRecvFlag(void);
void FUN_0232c570(void);

u32 WMi_InitCore(void *sysBuf, u16 dmaNo, u32 bufSize)
{
    u32 saved = OS_DisableInterrupts();
    int i;
    int port;

    if (G_023bd8a0.initialized) {
        OS_RestoreInterrupts(saved);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (sysBuf == NULL) {
        OS_RestoreInterrupts(saved);
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (dmaNo > 3) {
        OS_RestoreInterrupts(saved);
        return WM_ERRCODE_INVALID_PARAM;
    }
    if ((u32)sysBuf & 0x1f) {
        OS_RestoreInterrupts(saved);
        return WM_ERRCODE_INVALID_PARAM;
    }

    PXI_Init();
    if (!PXI_IsCallbackReady(PXI_FIFO_TAG_WM, 1)) {
        OS_RestoreInterrupts(saved);
        return WM_ERRCODE_WM_DISABLE;
    }

    DC_InvalidateRange(sysBuf, bufSize);
    MIi_DmaFill32(dmaNo, sysBuf, 0, bufSize, 1);

    G_023bd8a0.wm9buf = (WMArm9Buf *)sysBuf;
    ((WMArm9Buf *)sysBuf)->arm7buf = (u8 *)sysBuf + 0x200;
    G_023bd8a0.wm9buf->status = (WMStatus *)(G_023bd8a0.wm9buf->arm7buf + 0x300);
    G_023bd8a0.wm9buf->fifo9to7 = (u8 *)G_023bd8a0.wm9buf->status + 0x800;
    G_023bd8a0.wm9buf->fifo7to9 = G_023bd8a0.wm9buf->fifo9to7 + WM_APIFIFO_BUF_SIZE;
    WmClearFifoRecvFlag();

    G_023bd8a0.wm9buf->dmaNo = dmaNo;
    G_023bd8a0.wm9buf->connectedAidBitmap = 0;
    G_023bd8a0.wm9buf->myAid = 0;
    for (port = 0; port < WM_SYSTEM_PORT_COUNT; port++) {
        G_023bd8a0.wm9buf->portCallbackTable[port] = NULL;
        G_023bd8a0.wm9buf->portCallbackArg[port] = NULL;
    }

    OS_InitMessageQueue(G_023bd8b8, G_023bd8d8, WM_ARM7_CMD_BUF_COUNT);
    for (i = 0; i < WM_ARM7_CMD_BUF_COUNT; i++) {
        G_023bd960[i][0] = 0x8000;
        DC_FlushRange(G_023bd960[i], 2);
        OS_SendMessage(G_023bd8b8, G_023bd960[i], OS_MESSAGE_BLOCK);
    }

    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_WM, (void *)FUN_0232c570);
    G_023bd8a0.initialized = TRUE;
    OS_RestoreInterrupts(saved);
    return WM_ERRCODE_SUCCESS;
}

