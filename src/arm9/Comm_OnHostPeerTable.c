// decomp: module=unk_autoload_0 addr=0x0232ad44 name=Comm_OnHostPeerTable
#include "include/comm_state.h"

#pragma thumb on

void FUN_02337584(const void *src, void *dest, u32 size);
void CommLink_DumpPeerTable(void);
void Comm_SetState(int state);

void Comm_OnHostPeerTable(const u8 *data)
{
    CommPacketHeader header;

    FUN_02337584(data, &header, sizeof(header));
    FUN_02337584(data + sizeof(header), G_023bd7b4, sizeof(G_023bd7b4));
    CommLink_DumpPeerTable();
    if (Comm_GetState() == 8 || Comm_GetState() == 9) {
        Comm_SetState(6);
    }
}
