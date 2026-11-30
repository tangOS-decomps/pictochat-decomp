// decomp: module=unk_autoload_0 addr=0x02332be8 name=CTRDG_TerminateForPulledOut
#include "include/ctrdg_common.h"
#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/os/system.h"
#include "include/ctrdg_pxi.h"

#define CTRDG_PXI_COMMAND_TERMINATE 2

// Game Pak pulled out: tell the ARM7 to stop, then stop here too.
void CTRDG_TerminateForPulledOut(void)
{
    CTRDGi_SendtoPxi(CTRDG_PXI_COMMAND_TERMINATE);
    OSi_TerminateAfterExitHook();
}

