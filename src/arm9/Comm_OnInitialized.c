// decomp: module=unk_autoload_0 addr=0x02329a8c name=Comm_OnInitialized
#include "include/comm_state.h"

void Comm_SetState(int state);
u8 *Comm_GetStatusBuffer(void);

void Comm_OnInitialized(void *arg)
{
    const WMCallback *cb = arg;

    if (cb->errcode == 0) {
        u8 *mac;

        Comm_SetState(1);
        mac = Comm_GetStatusBuffer() + 0xe0;
        *(u16 *)&G_023bd5e0.macAddress[0] = (u16)(mac[0] << 8 | mac[1]);
        *(u16 *)&G_023bd5e0.macAddress[2] = (u16)(mac[2] << 8 | mac[3]);
        *(u16 *)&G_023bd5e0.macAddress[4] = (u16)(mac[4] << 8 | mac[5]);
    } else {
        Comm_SetState(0);
    }
}
