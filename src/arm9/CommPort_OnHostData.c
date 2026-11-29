// decomp: module=unk_autoload_0 addr=0x0232ba40 name=CommPort_OnHostData
#include "include/comm_state.h"

#pragma thumb on

u16 CommLink_GetAid(void);
BOOL CommRing_Push(CommRing *ring, const void *src, u32 size);
void Comm_DropLink(void);
void Comm_SetState(int state);
void CommPort_HostNextAnnounce(void);

void CommPort_OnHostData(const WMPortRecvCallback *arg)
{
    if (CommLink_GetAid() != 0) {
        return;
    }
    if (!CommRing_Push(&G_023bd864, arg->data, arg->length)) {
        Comm_DropLink();
        Comm_SetState(12);
        return;
    }
    if (G_023bd814.announceState == 0) {
        CommPort_HostNextAnnounce();
    }
}
