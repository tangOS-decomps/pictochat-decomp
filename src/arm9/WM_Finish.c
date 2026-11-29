// decomp: module=unk_autoload_0 addr=0x0232c374 name=WM_Finish
#include "include/game_common.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

#define WM_ERRCODE_SUCCESS       0
#define WM_ERRCODE_ILLEGAL_STATE 3
#define WM_STATE_READY           0
#define PXI_FIFO_TAG_WM          10

/* NitroSDK wm_system.c state: whether WM is initialised, and the shared ARM7 buffer. */
typedef struct {
    u16 initialized;
    u16 pad_2;
    void *wm9buf;
} WMSystemState;

extern WMSystemState G_023bd8a0;

void WmClearFifoRecvFlag(void);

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

