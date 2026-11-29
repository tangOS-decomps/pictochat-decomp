// decomp: module=unk_autoload_0 addr=0x0232ac90 name=Comm_OnPeerTablePacket
#include "include/comm_state.h"

#pragma thumb on

void FUN_02337584(const void *src, void *dest, u32 size);
void CommLink_SendPeerTable(void);
void Comm_SetState(int state);

void Comm_OnPeerTablePacket(const void *data)
{
    CommPacketHeader header;

    FUN_02337584(data, &header, sizeof(header));
    CommLink_SendPeerTable();
    if (Comm_GetState() == 10) {
        Comm_SetState(7);
    }
}
