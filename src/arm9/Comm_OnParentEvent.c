// decomp: module=unk_autoload_0 addr=0x0232ae14 name=Comm_OnParentEvent
#include "include/comm_state.h"

#pragma thumb on

/* Host event codes (WM_STATECODE_*). */
#define COMM_EVENT_PARENT_START 0
#define COMM_EVENT_BEACON_SENT  2
#define COMM_EVENT_CONNECTED    7
#define COMM_EVENT_DISCONNECTED 9

BOOL Comm_HandleRequest(void);
void CommLink_CancelTimer(void);
void Comm_SetState(int state);
void CommLink_ArmTimer(const WMStartParentCallback *cb);
void Comm_OnBeaconSent(const WMStartParentCallback *arg);
void Comm_OnChildJoined(const WMStartParentCallback *arg);
void Comm_OnChildLeft(const WMStartParentCallback *arg);

void Comm_OnParentEvent(void *arg)
{
    const WMStartParentCallback *cb = arg;

    if (Comm_HandleRequest()) {
        CommLink_CancelTimer();
        return;
    }
    if (cb->errcode == 0 && cb->state == COMM_EVENT_DISCONNECTED && G_023bd698.leaveRequested != 0) {
        return;
    }
    if (cb->errcode == 0) {
        switch (cb->state) {
        case COMM_EVENT_PARENT_START:
            CommLink_ArmTimer(cb);
            break;
        case COMM_EVENT_BEACON_SENT:
            Comm_OnBeaconSent(cb);
            break;
        case COMM_EVENT_CONNECTED:
            Comm_OnChildJoined(cb);
            break;
        case COMM_EVENT_DISCONNECTED:
            Comm_OnChildLeft(cb);
            break;
        }
    } else {
        Comm_SetState(12);
    }
}
