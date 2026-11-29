// decomp: module=unk_autoload_0 addr=0x0232ac1c name=Comm_OnChildLeft
#include "include/comm_state.h"

#pragma thumb on

void FUN_0232a648(u16 aid, const u8 *macAddress);
void CommLink_SendPeerTable(void);
void Comm_SetState(int state);
void CommPort_Reset(void);
void Comm_BeginRequest(CommCallback callback, BOOL force);
void Comm_ReopenRoom(const CommCallbackArg *arg);

void Comm_OnChildLeft(const CommParentEventArg *arg)
{
    FUN_0232a648(arg->aid, NULL);
    CommLink_SendPeerTable();
    G_023bd698.memberCount--;
    G_023bd698.unk_38 = 1;
    if (G_023bd698.memberCount <= 1) {
        Comm_SetState(2);
        if (G_023bd698.leaveRequested == 0) {
            CommPort_Reset();
            Comm_BeginRequest(Comm_ReopenRoom, FALSE);
        }
    }
}
