// decomp: module=unk_autoload_0 addr=0x0232abc0 name=Comm_OnChildJoined
#include "include/comm_link.h"
#include "include/comm_send_queue.h"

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
