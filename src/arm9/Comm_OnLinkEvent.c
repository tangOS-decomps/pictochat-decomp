// decomp: module=unk_autoload_0 addr=0x0232aa3c name=Comm_OnLinkEvent
#include "include/comm_state.h"

#pragma thumb on

#define COMM_IND_STATE_PEER_CHANGED 0x15

BOOL Comm_HandleRequest(void);
BOOL CommLink_CheckLeaving(void);
void Comm_OnHostPacket(const WMPortRecvCallback *cb);
void Comm_OnControlPacket(const WMPortRecvCallback *cb);

void Comm_OnLinkEvent(void *arg)
{
    const WMPortRecvCallback *cb = arg;
    int state;

    if (Comm_HandleRequest() || CommLink_CheckLeaving()) {
        return;
    }
    state = Comm_GetState();
    if (state != 7 && state != 6 && state != 10 && state != 9) {
        return;
    }
    if (cb->state == COMM_IND_STATE_PEER_CHANGED) {
        if (G_023bd698.aid != 0 && G_023bd698.aid < COMM_PEER_COUNT) {
            Comm_OnHostPacket(cb);
        } else {
            Comm_OnControlPacket(cb);
        }
    }
}
