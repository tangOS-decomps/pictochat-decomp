//cpp
// decomp: module=unk_autoload_0 addr=0x02332be8 name=CTRDG_TerminateForPulledOut
#include "include/ctrdg_common.h"

#define CTRDG_PXI_COMMAND_TERMINATE 2

extern "C" {

void CTRDGi_SendtoPxi(u32 data);
void OSi_TerminateAfterExitHook(void);

// Game Pak pulled out: tell the ARM7 to stop, then stop here too.
void CTRDG_TerminateForPulledOut(void)
{
    CTRDGi_SendtoPxi(CTRDG_PXI_COMMAND_TERMINATE);
    OSi_TerminateAfterExitHook();
}

}
