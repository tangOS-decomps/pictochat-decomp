// decomp: module=unk_autoload_0 addr=0x0232af28 name=Comm_StartWMConnect
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

extern int Comm_HasFailed(void);
extern void Comm_SetState(int);

void Comm_StartWMConnect(const WMBssDesc *bssDesc)
{
    if (Comm_HasFailed() == 0 && WM_StartConnectEx(Comm_OnChildEvent, bssDesc, NULL, TRUE, 0) != 2)
        Comm_SetState(0xc);
}
