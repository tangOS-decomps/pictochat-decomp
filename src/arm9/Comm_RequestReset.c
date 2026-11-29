// decomp: module=unk_autoload_0 addr=0x023298c0 name=Comm_RequestReset
#include "include/comm_state.h"

// Registers Comm_OnBeginRequest through Comm_BeginRequest when Comm_GetState reports
// non-zero - the callback-pool-word shape of Comm_EndWMScan.

#pragma thumb on
extern int Comm_GetState(void);
void Comm_RequestReset(void)
{
    if (Comm_GetState() != 0) Comm_BeginRequest(Comm_OnBeginRequest, 1);
}
