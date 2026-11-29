// decomp: module=unk_autoload_0 addr=0x0232a5f8 name=Comm_StartHost
#include "include/comm_state.h"

#pragma thumb on

void CommLink_CancelTimer(void);
void Comm_SetState(int state);
void Comm_SetupParentParam(void);
void Comm_SetWMParentParam(void);

void Comm_StartHost(u32 unk_2c)
{
    if (Comm_GetState() == 1) {
        CommLink_CancelTimer();
        Comm_SetState(4);
        G_023bd698.unk_2c = unk_2c;
        Comm_SetupParentParam();
        Comm_SetWMParentParam();
    }
}
