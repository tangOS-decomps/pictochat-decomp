// decomp: module=unk_autoload_0 addr=0x0232ad10 name=Comm_OnHostPacket
#include "include/comm_state.h"

#pragma thumb on

void FUN_02337584(const void *src, void *dest, u32 size);
void Comm_OnHostPeerTable(const void *data);

void Comm_OnHostPacket(const CommPortRecvArg *arg)
{
    u16 head[2];

    if (arg->length != 0) {
        FUN_02337584(arg->data, head, sizeof(head));
        switch (head[0]) {
        case 4:
            Comm_OnHostPeerTable(arg->data);
            break;
        case 5:
            break;
        case 6:
            break;
        }
    }
}
