// decomp: module=unk_autoload_0 addr=0x02329858 name=Comm_RequestEnd
#include "include/comm_state.h"

// Clears G_023bd5e0.endMode and re-arms the Comm_OnBeginRequest callback,
// but only while Comm_GetState reports active.

#pragma thumb on
extern int Comm_GetState(void);
void Comm_RequestEnd(void)
{
    if (Comm_GetState() != 0) {
        G_023bd5e0.endMode = 0;
        Comm_BeginRequest(Comm_OnBeginRequest, 1);
    }
}
