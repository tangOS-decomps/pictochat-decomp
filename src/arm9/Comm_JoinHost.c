// decomp: module=unk_autoload_0 addr=0x0232a620 name=Comm_JoinHost
#include "include/comm_state.h"

#pragma thumb on

void Comm_SetState(int state);
void Comm_StartWMConnect(u8 *bssDesc);

void Comm_JoinHost(CommHost *host, u32 unk_48)
{
    if (Comm_GetState() == 1) {
        Comm_SetState(5);
        G_023bd698.unk_48 = unk_48;
        Comm_StartWMConnect(host->bssDesc);
    }
}
