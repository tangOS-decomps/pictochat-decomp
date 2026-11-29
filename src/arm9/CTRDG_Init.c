// decomp: module=unk_autoload_0 addr=0x023329cc name=CTRDG_Init
#include "include/ctrdg_pxi.h"

extern CTRDGiTaskWork G_023c1400;

void PXI_Init(void);                                                    // PXI_Init
BOOL PXI_IsCallbackReady(int tag, int proc);                                       // PXI_IsCallbackReady
void PXI_SetFifoRecvCallback(int tag, void (*callback)(u32 tag, u32 data, BOOL err));  // PXI_SetFifoRecvCallback
void CTRDGi_InitModuleInfo(void);
void CTRDGi_InitTaskThread(CTRDGiTaskWork *work);

// One-time setup of the Game Pak library.
void CTRDG_Init(void)
{
    if (CTRDGi_Statics.initialized)
        return;
    CTRDGi_Statics.initialized = TRUE;

    CTRDGi_InitCommon();
    CTRDGi_Statics.isPulledOut = FALSE;

    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_CTRDG, PXI_PROC_ARM7))
        ;

    // Ask the ARM7 what is in slot 2, then listen for pull-out reports.
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CTRDG, CTRDGi_CallbackForInitModuleInfo);
    CTRDGi_InitModuleInfo();
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CTRDG, NULL);
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CTRDG, CTRDGi_PulledOutCallback);
    CTRDGi_Statics.callback = NULL;

    CTRDGi_InitTaskThread(&G_023c1400);
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_CTRDG_PHI, CTRDGi_CallbackForSetPhi);
    CTRDG_Enable(FALSE);
}
