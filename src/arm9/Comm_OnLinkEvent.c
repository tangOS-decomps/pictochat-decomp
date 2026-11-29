// decomp: module=unk_autoload_0 addr=0x0232aa3c name=Comm_OnLinkEvent
#include "include/comm_state.h"

#pragma thumb on

#define COMM_IND_STATE_PEER_CHANGED 0x15

BOOL Comm_HandleRequest(void);
BOOL CommLink_CheckLeaving(void);
void Comm_OnHostPacket(const CommCallbackArg *arg);
void Comm_OnControlPacket(const CommCallbackArg *arg);

void Comm_OnLinkEvent(const CommCallbackArg *arg)
{
    int state;

    if (Comm_HandleRequest() || CommLink_CheckLeaving()) {
        return;
    }
    state = Comm_GetState();
    if (state != 7 && state != 6 && state != 10 && state != 9) {
        return;
    }
    if (arg->state == COMM_IND_STATE_PEER_CHANGED) {
        if (G_023bd698.aid != 0 && G_023bd698.aid < COMM_PEER_COUNT) {
            Comm_OnHostPacket(arg);
        } else {
            Comm_OnControlPacket(arg);
        }
    }
}
