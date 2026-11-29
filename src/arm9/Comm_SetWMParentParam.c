// decomp: module=unk_autoload_0 addr=0x0232ada8 name=Comm_SetWMParentParam
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on
extern int Comm_HasFailed(void);
extern void Comm_SetState(int);
void Comm_SetWMParentParam(void)
{
    if (Comm_HasFailed() == 0 && WM_SetParentParameter(Comm_OnParentParamSet, G_023bd698.parentParam) != 2)
        Comm_SetState(0xc);
}
