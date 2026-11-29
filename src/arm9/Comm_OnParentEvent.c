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
void CommLink_ArmTimer(const CommParentEventArg *arg);
void Comm_OnBeaconSent(const CommParentEventArg *arg);
void Comm_OnChildJoined(const CommParentEventArg *arg);
void Comm_OnChildLeft(const CommParentEventArg *arg);

void Comm_OnParentEvent(const CommParentEventArg *arg)
{
    if (Comm_HandleRequest()) {
        CommLink_CancelTimer();
        return;
    }
    if (arg->result == 0 && arg->state == COMM_EVENT_DISCONNECTED && G_023bd698.leaveRequested != 0) {
        return;
    }
    if (arg->result == 0) {
        switch (arg->state) {
        case COMM_EVENT_PARENT_START:
            CommLink_ArmTimer(arg);
            break;
        case COMM_EVENT_BEACON_SENT:
            Comm_OnBeaconSent(arg);
            break;
        case COMM_EVENT_CONNECTED:
            Comm_OnChildJoined(arg);
            break;
        case COMM_EVENT_DISCONNECTED:
            Comm_OnChildLeft(arg);
            break;
        }
    } else {
        Comm_SetState(12);
    }
}
