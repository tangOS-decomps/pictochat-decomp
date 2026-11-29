// decomp: module=unk_autoload_0 addr=0x0232a994 name=CommLink_OnRejoinAlarm
#include "include/comm_state.h"

#pragma thumb on

typedef struct {
    u8 unk_0[0xe0];
    u8 macAddress[6];   /* 0xe0 */
} CommOwnStatus;

int Comm_GetState(void);
void CommChannels_SetHostFilter(BOOL (*filter)(void *bss));
void FUN_02337584(const void *src, void *dest, u32 size);
void CommLink_SendPeerTable(void);
u16 CommLink_DumpPeerTable(void);
void CommLink_ClearPeerTable(void);
CommOwnStatus *Comm_GetStatusBuffer(void);
void FUN_0232a648(u16 aid, const u8 *macAddress);

void CommLink_OnRejoinAlarm(void *arg)
{
    G_023bd698.unk_14 = 0;
    CommChannels_SetHostFilter(NULL);
    if (G_023bd698.aid == 0 && Comm_GetState() == 7) {
        FUN_02337584(G_023bd754, G_023bd7b4, sizeof(G_023bd7b4));
        CommLink_SendPeerTable();
        CommLink_DumpPeerTable();
        return;
    }
    if (Comm_GetState() != 6) {
        G_023bd698.aid = 0xffff;
        CommLink_ClearPeerTable();
        FUN_0232a648(0, Comm_GetStatusBuffer()->macAddress);
    }
}
