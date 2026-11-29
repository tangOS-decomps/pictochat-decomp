// decomp: module=unk_autoload_0 addr=0x0232c374 name=WM_Finish
#include "include/wm_system.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/wm/wm.h"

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

