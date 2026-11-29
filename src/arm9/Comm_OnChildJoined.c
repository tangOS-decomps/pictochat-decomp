// decomp: module=unk_autoload_0 addr=0x0232abc0 name=Comm_OnChildJoined
#include "include/comm_state.h"

#pragma thumb on

void CommLink_CancelTimer(void);
void Comm_SetState(int state);
void CommSendQueue_Clear(void);
void CommLink_ClearPeerTable(void);
void Comm_SetGameInfo(u16 tag, u8 unk_5);
void Comm_SetWMGameInfo(void);
void FUN_0232a648(u16 aid, const u8 *macAddress);

void Comm_OnChildJoined(const WMStartParentCallback *arg)
{
    G_023bd698.memberCount++;
    G_023bd698.unk_38 = 1;
    if (Comm_GetState() == 4) {
        CommLink_CancelTimer();
        Comm_SetState(8);
        G_023bd698.aid = 0;
        G_023bd698.unk_2c = 0;
        CommSendQueue_Clear();
        CommLink_ClearPeerTable();
        G_023bd698.unk_1c = 1;
        Comm_SetGameInfo(COMM_TAG_JOIN_NOW, G_023bd698.memberCount);
        Comm_SetWMGameInfo();
    }
    FUN_0232a648(arg->aid, arg->macAddress);
}
