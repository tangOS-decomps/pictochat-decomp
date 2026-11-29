// decomp: module=unk_autoload_0 addr=0x0232b00c name=Comm_WMDisconnect
#include "include/nitro/wm/wm.h"

#pragma thumb on
extern int Comm_HasFailed(void);
extern void Comm_SetState(int);
extern void Comm_OnDisconnectDone(void);
void Comm_WMDisconnect(int a)
{
    if (Comm_HasFailed() == 0 && WM_Disconnect(Comm_OnDisconnectDone, a) != 2)
        Comm_SetState(0xc);
}
