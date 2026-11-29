// decomp: module=unk_autoload_0 addr=0x023329cc name=CTRDG_Init
#include "include/ctrdg_pxi.h"

extern CTRDGiTaskWork G_023c1400;

void FUN_023381f8(void);                                                    // PXI_Init
BOOL FUN_023382f8(int tag, int proc);                                       // PXI_IsCallbackReady
void FUN_023382ac(int tag, void (*callback)(u32 tag, u32 data, BOOL err));  // PXI_SetFifoRecvCallback
void FUN_02332a44(void);                                                    // CTRDGi_InitModuleInfo
void CTRDGi_InitTaskThread(CTRDGiTaskWork *work);

// One-time setup of the Game Pak library.
void CTRDG_Init(void)
{
    if (CTRDGi_Statics.initialized)
        return;
    CTRDGi_Statics.initialized = TRUE;

    CTRDGi_InitCommon();
    CTRDGi_Statics.isPulledOut = FALSE;

    FUN_023381f8();
    while (!FUN_023382f8(PXI_FIFO_TAG_CTRDG, PXI_PROC_ARM7))
        ;

    // Ask the ARM7 what is in slot 2, then listen for pull-out reports.
    FUN_023382ac(PXI_FIFO_TAG_CTRDG, CTRDGi_CallbackForInitModuleInfo);
    FUN_02332a44();
    FUN_023382ac(PXI_FIFO_TAG_CTRDG, NULL);
    FUN_023382ac(PXI_FIFO_TAG_CTRDG, CTRDGi_PulledOutCallback);
    CTRDGi_Statics.callback = NULL;

    CTRDGi_InitTaskThread(&G_023c1400);
    FUN_023382ac(PXI_FIFO_TAG_CTRDG_PHI, CTRDGi_CallbackForSetPhi);
    CTRDG_Enable(FALSE);
}
