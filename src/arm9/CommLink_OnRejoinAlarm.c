// decomp: module=unk_autoload_0 addr=0x0232a994 name=CommLink_OnRejoinAlarm
#include "include/comm_link.h"
#include "include/comm_channel.h"
#include "include/nitro/mi/memory.h"

void CommLink_OnRejoinAlarm(void *arg)
{
    G_023bd698.rejoining = 0;
    CommChannels_SetHostFilter(NULL);
    if (G_023bd698.aid == 0 && Comm_GetState() == 7) {
        MI_CpuCopy8(G_023bd754, G_023bd7b4, sizeof(G_023bd7b4));
        CommLink_SendPeerTable();
        CommLink_DumpPeerTable();
        return;
    }
    if (Comm_GetState() != 6) {
        G_023bd698.aid = 0xffff;
        CommLink_ClearPeerTable();
        FUN_0232a648(0, Comm_GetStatusBuffer()->MacAddress);
    }
}
