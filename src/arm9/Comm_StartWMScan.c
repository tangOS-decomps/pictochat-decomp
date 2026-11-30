// decomp: module=unk_autoload_0 addr=0x0232a0b8 name=Comm_StartWMScan
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

extern void Comm_SetupScanParam(void);

void Comm_StartWMScan(void)
{
    if (Comm_HasFailed() == 0 && (Comm_SetupScanParam(), WM_StartScan(Comm_OnScanEvent, G_023bd60c.scanParam) != 2))
        Comm_SetState(COMM_STATE_FAILED);
}
