// decomp: module=unk_autoload_0 addr=0x0232a0b8 name=Comm_StartWMScan
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on
extern int Comm_HasFailed(void);
extern void Comm_SetupScanParam(void);
extern void Comm_SetState(int);

void Comm_StartWMScan(void)
{
    if (Comm_HasFailed() == 0 && (Comm_SetupScanParam(), WM_StartScan(Comm_OnScanEvent, G_023bd60c.scanParam) != 2))
        Comm_SetState(0xc);
}
