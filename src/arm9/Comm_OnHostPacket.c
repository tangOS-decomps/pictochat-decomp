#include "include/comm_state.h"
#include "include/nitro/mi/memory.h"
#include "include/comm_link.h"

void Comm_OnHostPacket(const WMPortRecvCallback *arg)
{
    u16 head[2];

    if (arg->length != 0) {
        MI_CpuCopy8(arg->data, head, sizeof(head));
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
