// decomp: module=unk_autoload_0 addr=0x0232af58 name=Comm_OnChildEvent
#include "include/comm_state.h"

#pragma thumb on

/* Child event codes (WM_STATECODE_*). */
#define COMM_EVENT_BEACON_LOST  6
#define COMM_EVENT_CONNECTED    7
#define COMM_EVENT_BEACON_RECV  8
#define COMM_EVENT_DISCONNECTED 9

#define COMM_RESULT_FAILED      1
#define COMM_RESULT_NO_ENTRY    12

BOOL Comm_HandleRequest(void);
void Comm_ScheduleReset(void);
void Comm_SetState(int state);
void Comm_OnBeaconLost(const CommConnectArg *arg);
void Comm_OnConnected(const CommConnectArg *arg);
void Comm_OnBeaconRecv(const CommConnectArg *arg);
void Comm_OnDisconnected(const CommConnectArg *arg);
void Comm_BeginRequest(CommCallback callback, BOOL force);
void Comm_RetryOpenRoom(const CommCallbackArg *arg);

void Comm_OnChildEvent(const CommConnectArg *arg)
{
    if (Comm_HandleRequest()) {
        return;
    }
    if (arg->result == 0 && arg->state == COMM_EVENT_DISCONNECTED && G_023bd698.leaveRequested != 0) {
        Comm_ScheduleReset();
        return;
    }
    if (arg->result == 0) {
        switch (arg->state) {
        case COMM_EVENT_BEACON_LOST:
            Comm_OnBeaconLost(arg);
            break;
        case COMM_EVENT_CONNECTED:
            Comm_OnConnected(arg);
            break;
        case COMM_EVENT_BEACON_RECV:
            Comm_OnBeaconRecv(arg);
            break;
        case COMM_EVENT_DISCONNECTED:
            Comm_OnDisconnected(arg);
            break;
        default:
            Comm_SetState(12);
            break;
        }
    } else if (arg->result == COMM_RESULT_FAILED) {
        if (G_023bd698.unk_48 != 0) {
            Comm_BeginRequest(Comm_RetryOpenRoom, FALSE);
        } else {
            Comm_SetState(1);
        }
    } else if (arg->result == COMM_RESULT_NO_ENTRY) {
        Comm_SetState(13);
    } else {
        Comm_SetState(12);
    }
}
