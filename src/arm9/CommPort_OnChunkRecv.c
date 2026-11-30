// decomp: module=unk_autoload_0 addr=0x0232bb9c name=CommPort_OnChunkRecv
#include "include/comm_ring.h"
#include "include/comm_link.h"
#include "include/comm_send_queue.h"
#include "include/comm_port.h"
#include "include/nitro/mi/memory.h"

void CommPort_OnChunkRecv(const WMPortRecvCallback *arg)
{
    CommChunkHeader header;

    if (arg->length == 0) {
        return;
    }
    MI_CpuCopy8(arg->data, &header, sizeof(header));
    MI_CpuCopy8((u8 *)arg->data + sizeof(header), G_023bd814.recvBuf + header.offset, header.size);

    if (CommLink_GetAid() == 0) {
        if (G_023bd814.lastOffset == header.offset) {
            return;
        }
        G_023bd814.lastOffset = header.offset;
        if (G_023bd814.relayBusy == 0) {
            G_023bd814.relayBusy = 1;
            MI_CpuCopy8(arg->data, G_023bd814.buf_10, arg->length);
            CommSendQueue_Add(COMM_PORT_DATA, G_023bd814.buf_10, arg->length, COMM_AID_ALL, CommPort_OnSendDone);
            return;
        }
        if (!CommRing_Push(&G_023bd854, arg->data, arg->length)) {
            Comm_DropLink();
            Comm_SetState(COMM_STATE_FAILED);
        }
        return;
    }

    G_023bd814.lastOffset = header.offset;
    if (header.last != 1 || G_023bd814.peer == COMM_PEER_NONE) {
        return;
    }
    if (header.sender == CommLink_GetAid()) {
        if (G_023bd814.sending == 2) {
            G_023bd814.sending = 0;
        }
        CommPort_SendDone(1);
    }
    if (G_023bd814.onReceive != NULL) {
        G_023bd814.onReceive(G_023bd814.peer, G_023bd814.recvBuf, G_023bd814.recvSize);
    }
    G_023bd814.peer = COMM_PEER_NONE;
    G_023bd814.lastOffset = -1;
}
