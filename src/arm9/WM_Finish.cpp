//cpp
// decomp: module=unk_autoload_0 addr=0x0232c374 name=WM_Finish
#include "include/game_common.h"

#pragma thumb on

namespace IRQ {
u32 Disable();
void Restore(u32 saved);
}

extern "C" {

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

int WMi_CheckInitialized(void);
int WMi_CheckStateEx(int count, ...);
void WmClearFifoRecvFlag(void);
void PXI_SetFifoRecvCallback(int tag, void *callback);

int WM_Finish(void)
{
    u32 saved = IRQ::Disable();
    int result;

    if (WMi_CheckInitialized() != WM_ERRCODE_SUCCESS) {
        IRQ::Restore(saved);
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
    IRQ::Restore(saved);
    return WM_ERRCODE_SUCCESS;
}

}
