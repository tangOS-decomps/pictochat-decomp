// decomp: module=unk_autoload_0 addr=0x02332b94 name=CTRDGi_CallbackForInitModuleInfo
#include "include/ctrdg_pxi.h"
#include "include/nitro/os/system.h"
#include "include/nitro/ctrdg/ctrdg.h"

// PXI handler while CTRDG_Init waits for the module info.
void CTRDGi_CallbackForInitModuleInfo(PXIFifoTag tag, u32 data, BOOL err)
{
    if ((data & CTRDG_PXI_COMMAND_MASK) == CTRDG_PXI_COMMAND_INIT_MODULE_INFO)
        CTRDGi_ModuleInfoReady = TRUE;
    else
        OSi_TerminateAfterExitHook();
}
