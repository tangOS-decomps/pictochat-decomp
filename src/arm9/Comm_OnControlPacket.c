// decomp: module=unk_autoload_0 addr=0x0232ac60 name=Comm_OnControlPacket
#include "include/comm_state.h"

#pragma thumb on

#define COMM_PACKET_PEER_TABLE 6

void FUN_02337584(const void *src, void *dest, u32 size);
void Comm_OnPeerTablePacket(const void *data);

void Comm_OnControlPacket(const CommPortRecvArg *arg)
{
    u16 head[2];

    if (arg->length != 0) {
        FUN_02337584(arg->data, head, sizeof(head));
        switch (head[0]) {
        case 4:
        case 5:
            break;
        case COMM_PACKET_PEER_TABLE:
            Comm_OnPeerTablePacket(arg->data);
            break;
        }
    }
}
