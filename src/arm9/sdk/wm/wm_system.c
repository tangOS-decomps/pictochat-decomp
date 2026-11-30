// flags: -O4,p
#include "include/wm_system.h"
#include "include/nitro/wm/wm.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/message.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/mi/memory.h"

#pragma push
#pragma thumb on

int WM_Init(void *sysBuf, u16 dmaNo)
{
    int result = WMi_InitCore(sysBuf, dmaNo, 0xf00);

    if (result == WM_ERRCODE_SUCCESS) {
        G_023bd8a0.wm9buf->scanOnlyFlag = FALSE;
    }
    return result;
}
#pragma pop

#pragma push
#pragma thumb on
/* The loops below keep their per-pass index arithmetic and entry jump in the ROM. */
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
#pragma opt_common_subs off

#define WM_SYSTEM_PORT_COUNT    16
#define WM_ARM7_CMD_BUF_COUNT   10

extern OSMessage G_023bd8d8[WM_ARM7_CMD_BUF_COUNT];   /* message slots for the free-buffer queue */
extern u16 G_023bd960[WM_ARM7_CMD_BUF_COUNT][WM_APIFIFO_BUF_SIZE / 2];

int WMi_InitCore(void *sysBuf, u16 dmaNo, u32 bufSize)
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
    ((WMArm9Buf *)sysBuf)->WM7 = (u8 *)sysBuf + 0x200;
    G_023bd8a0.wm9buf->status = (WMStatus *)((u8 *)G_023bd8a0.wm9buf->WM7 + 0x300);
    G_023bd8a0.wm9buf->fifo9to7 = (u8 *)G_023bd8a0.wm9buf->status + 0x800;
    G_023bd8a0.wm9buf->fifo7to9 = (u8 *)G_023bd8a0.wm9buf->fifo9to7 + WM_APIFIFO_BUF_SIZE;
    WmClearFifoRecvFlag();

    G_023bd8a0.wm9buf->dmaNo = dmaNo;
    G_023bd8a0.wm9buf->connectedAidBitmap = 0;
    G_023bd8a0.wm9buf->myAid = 0;
    for (port = 0; port < WM_SYSTEM_PORT_COUNT; port++) {
        G_023bd8a0.wm9buf->portCallbackTable[port] = NULL;
        G_023bd8a0.wm9buf->portCallbackArgument[port] = NULL;
    }

    OS_InitMessageQueue(&G_023bd8b8, G_023bd8d8, WM_ARM7_CMD_BUF_COUNT);
    for (i = 0; i < WM_ARM7_CMD_BUF_COUNT; i++) {
        G_023bd960[i][0] = 0x8000;
        DC_StoreRange(G_023bd960[i], 2);
        OS_SendMessage(&G_023bd8b8, G_023bd960[i], OS_MESSAGE_BLOCK);
    }

    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_WM, FUN_0232c570);
    G_023bd8a0.initialized = TRUE;
    OS_RestoreInterrupts(saved);
    return WM_ERRCODE_SUCCESS;
}
#pragma pop

#pragma push
#pragma thumb on

int WM_Finish(void)
{
    u32 saved = OS_DisableInterrupts();
    int result;

    if (WMi_CheckInitialized() != WM_ERRCODE_SUCCESS) {
        OS_RestoreInterrupts(saved);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    /* The SDK's WM_CHECK_RESULT returns here without restoring interrupts. */
    result = WMi_CheckStateEx(1, WM_STATE_READY);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    WmClearFifoRecvFlag();
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_WM, NULL);
    G_023bd8a0.wm9buf = NULL;
    G_023bd8a0.initialized = 0;
    OS_RestoreInterrupts(saved);
    return WM_ERRCODE_SUCCESS;
}
#pragma pop

void WMi_SetCallbackTable(int apiId, WMCallbackFunc callback)
{
    G_023bd8a0.wm9buf->callbackTable[apiId] = callback;
}

#pragma push
#pragma thumb on

#define WM_BUF_BUSY        0x8000

u16 *WmGetCommandBuffer4Arm7(void)
{
    u16 *buffer;

    if (!OS_ReceiveMessage(&G_023bd8b8, (OSMessage *)&buffer, OS_MESSAGE_NOBLOCK)) {
        return NULL;
    }
    DC_InvalidateRange(buffer, 2);
    if ((*buffer & WM_BUF_BUSY) == 0) {
        OS_JamMessage(&G_023bd8b8, buffer, OS_MESSAGE_BLOCK);
        return NULL;
    }
    return buffer;
}
#pragma pop

#pragma push
#pragma thumb on

int WMi_SendCommand(int command, u16 paramNum, ...)
{
    va_list args;
    s32 i;
    int result;
    u16 *buffer;

    buffer = WmGetCommandBuffer4Arm7();
    if (buffer == NULL) {
        return WM_ERRCODE_FIFO_ERROR;
    }
    buffer[0] = command;
    va_start(args, paramNum);
    for (i = 0; i < paramNum; i++) {
        ((u32 *)buffer)[i + 1] = va_arg(args, u32);
    }
    va_end(args);
    DC_StoreRange(buffer, WM_APIFIFO_BUF_SIZE);
    result = PXI_SendWordByFifo(PXI_FIFO_TAG_WM, (u32)buffer, FALSE);
    OS_SendMessage(&G_023bd8b8, buffer, OS_MESSAGE_BLOCK);
    if (result < 0) {
        return WM_ERRCODE_FIFO_ERROR;
    }
    return WM_ERRCODE_OPERATING;
}
#pragma pop

#pragma push
#pragma thumb on

int WMi_SendCommandDirect(const void *data, u32 length)
{
    u16 *buffer;
    int result;

    buffer = WmGetCommandBuffer4Arm7();
    if (buffer == NULL) {
        return WM_ERRCODE_FIFO_ERROR;
    }
    MI_CpuCopy8(data, buffer, length);
    DC_StoreRange(buffer, length);
    result = PXI_SendWordByFifo(PXI_FIFO_TAG_WM, (u32)buffer, FALSE);
    OS_SendMessage(&G_023bd8b8, buffer, OS_MESSAGE_BLOCK);
    if (result < 0) {
        return WM_ERRCODE_FIFO_ERROR;
    }
    return WM_ERRCODE_OPERATING;
}
#pragma pop

WMArm9Buf *WMi_GetSystemWork(void)
{
    return G_023bd8a0.wm9buf;
}

int WMi_CheckInitialized(void)
{
    if (G_023bd8a0.initialized) {
        return WM_ERRCODE_SUCCESS;
    }
    return WM_ERRCODE_ILLEGAL_STATE;
}

#pragma push
#pragma thumb on

int WMi_CheckIdle(void)
{
    int result;

    result = WMi_CheckInitialized();
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    DC_InvalidateRange(&G_023bd8a0.wm9buf->status->state, 2);
    if (G_023bd8a0.wm9buf->status->state <= WM_STATE_STOP) {
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    return WM_ERRCODE_SUCCESS;
}
#pragma pop

#pragma push
#pragma thumb on

int WMi_CheckStateEx(s32 paramNum, ...)
{
    int result;
    u16 now;
    u32 state;
    va_list args;

    result = WMi_CheckInitialized();
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    DC_InvalidateRange(&G_023bd8a0.wm9buf->status->state, 2);
    now = G_023bd8a0.wm9buf->status->state;
    result = WM_ERRCODE_ILLEGAL_STATE;
    va_start(args, paramNum);
    for (; paramNum; paramNum--) {
        state = va_arg(args, u32);
        if (state == now) {
            result = WM_ERRCODE_SUCCESS;
        }
    }
    va_end(args);
    return result;
}
#pragma pop

#pragma push
// Clears bit 0 of the halfword at 0x02ffff96 if it is set. The register is read
// once and the loaded value reused for the write-back, not re-read.

#pragma thumb on
void WmClearFifoRecvFlag(void)
{
    unsigned short v = *(volatile unsigned short *)0x02ffff96;
    if (v & 1) *(volatile unsigned short *)0x02ffff96 = v & ~1;
}
#pragma pop

#pragma push
#pragma thumb on

u16 WM_GetAID(void)
{
    u32 saved = OS_DisableInterrupts();
    u16 value;

    if (G_023bd8a0.wm9buf != NULL) {
        value = G_023bd8a0.wm9buf->myAid;
    } else {
        value = 0;
    }
    OS_RestoreInterrupts(saved);
    return value;
}
#pragma pop

#pragma push
#pragma thumb on

u16 WM_GetConnectedAIDs(void)
{
    u32 saved = OS_DisableInterrupts();
    u32 value;

    if (G_023bd8a0.wm9buf != NULL) {
        value = G_023bd8a0.wm9buf->connectedAidBitmap;
    } else {
        value = 0;
    }
    OS_RestoreInterrupts(saved);
    return value;
}
#pragma pop
