// decomp: module=unk_autoload_0 addr=0x0232b00c name=Comm_WMDisconnect
#include "include/comm_state.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on
extern int Comm_HasFailed(void);
extern void Comm_SetState(int);
void Comm_WMDisconnect(u16 aid)
{
    if (Comm_HasFailed() == 0 && WM_Disconnect(Comm_OnDisconnectDone, aid) != 2)
        Comm_SetState(0xc);
}
