// flags: -O4,p
#include "include/comm_ring.h"
#include "include/comm_port.h"
#include "include/nitro/wm/wm.h"
#include "include/nitro/os/interrupt.h"
#include "include/comm_link.h"
#include "include/nitro/mi/memory.h"
#include "include/comm_send_queue.h"
#include "include/nitro/os/system.h"

#define PORT_PACKET_SIZE 0xc0
#define PORT_RING_COUNT  0x40

void CommPort_Init(u32 size)
{
    G_023bd814.sending = 0;
    G_023bd814.announceState = 0;
    G_023bd814.peer = COMM_PEER_NONE;
    G_023bd814.serial = 0;
    G_023bd814.onReceive = NULL;
    G_023bd814.lastOffset = -1;
    if (CommAlloc_023bd5fc != NULL) {
        G_023bd814.recvBuf = CommAlloc_023bd5fc(size, 0x20);
        G_023bd814.buf_34 = CommAlloc_023bd5fc(PORT_PACKET_SIZE, 0x20);
        G_023bd814.buf_c = CommAlloc_023bd5fc(PORT_PACKET_SIZE, 0x20);
        G_023bd814.buf_10 = CommAlloc_023bd5fc(PORT_PACKET_SIZE, 0x20);
    }
    G_023bd814.packetSize = PORT_PACKET_SIZE;
    CommRing_Init(&G_023bd864, 0x14, PORT_RING_COUNT);
    CommRing_Init(&G_023bd854, G_023bd814.packetSize, PORT_RING_COUNT);
    WM_SetPortCallback(COMM_PORT_CONTROL, CommPort_OnControlRecv, 0);
    WM_SetPortCallback(COMM_PORT_DATA, CommPort_OnDataRecv, 0);
}

void CommPort_Release(void)
{
    WM_SetPortCallback(COMM_PORT_CONTROL, NULL, 0);
    WM_SetPortCallback(COMM_PORT_DATA, NULL, 0);
    CommRing_Release(&G_023bd854);
    CommRing_Release(&G_023bd864);
    if (CommFree_023bd5ec != NULL) {
        CommFree_023bd5ec(G_023bd814.buf_10);
        CommFree_023bd5ec(G_023bd814.buf_c);
        CommFree_023bd5ec(G_023bd814.buf_34);
        CommFree_023bd5ec(G_023bd814.recvBuf);
    }
}

BOOL CommPort_CanSend(void)
{
    if ((Comm_GetState() == 6 || Comm_GetState() == 7) && G_023bd814.sending == 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL CommPort_Send(const void *data, u32 size)
{
    u32 saved = OS_DisableInterrupts();

    if (CommPort_CanSend()) {
        G_023bd814.sending = 1;
        G_023bd814.sendSize = size;
        G_02369d04 = data;
        G_023bd814.sentSize = 0;
        G_023bd814.lastOffset = -1;
        CommPort_AnnounceSend();
        OS_RestoreInterrupts(saved);
        return TRUE;
    }
    OS_RestoreInterrupts(saved);
    return FALSE;
}

void CommPort_SetReceiveCallback(CommPortRecvFunc callback)
{
    int saved = OS_DisableInterrupts();

    G_023bd814.onReceive = callback;
    OS_RestoreInterrupts(saved);
}

void CommPort_Reset(void)
{
    u32 saved = OS_DisableInterrupts();

    G_023bd814.peer = COMM_PEER_NONE;
    G_023bd814.sending = 0;
    G_023bd814.announceState = 0;
    G_023bd814.serial = 0;
    G_023bd814.relayBusy = 0;
    G_023bd814.controlPending = 0;
    CommRing_Clear(&G_023bd854);
    CommRing_Clear(&G_023bd864);
    OS_RestoreInterrupts(saved);
    WM_SetPortCallback(COMM_PORT_CONTROL, CommPort_OnControlRecv, 0);
    WM_SetPortCallback(COMM_PORT_DATA, CommPort_OnDataRecv, 0);
}

void CommPort_OnHostData(const WMPortRecvCallback *arg, const CommPortMsg *msg)
{
    if (CommLink_GetAid() != 0) {
        return;
    }
    if (!CommRing_Push(&G_023bd864, arg->data, arg->length)) {
        Comm_DropLink();
        Comm_SetState(COMM_STATE_FAILED);
        return;
    }
    if (G_023bd814.announceState == 0) {
        CommPort_HostNextAnnounce();
    }
}

void CommPort_OnTransferDone(const WMPortRecvCallback *arg, const CommPortMsg *msg)
{
    if (G_023bd814.controlPending != 0) {
        G_023bd814.announceState = 3;
    } else {
        G_023bd814.announceState = 0;
    }
    G_023bd814.lastOffset = -1;
    if (G_023bd814.onReceive != NULL && msg->unk_c != 0) {
        G_023bd814.onReceive(G_023bd814.peer, G_023bd814.recvBuf, G_023bd814.recvSize);
    }
    if (CommLink_GetAid() == 0 && G_023bd814.sending == 2) {
        G_023bd814.sending = 0;
        G_023bd814.peer = COMM_PEER_NONE;
    }
    CommPort_HostNextAnnounce();
}

#define COMM_IND_PORT_RECV 0x15

void FUN_0232ba7c(const WMPortRecvCallback *arg, const CommPortMsg *msg);

void CommPort_OnControlRecv(void *arg)
{
    const WMPortRecvCallback *cb = arg;
    CommPortMsg peek;
    CommPortMsg msg;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0 && cb->length != 0 && cb->state == COMM_IND_PORT_RECV) {
        MI_CpuCopy8(cb->data, &peek, sizeof(peek));
    }
    if (cb->errcode == 0 && cb->length != 0 && cb->state == COMM_IND_PORT_RECV) {
        MI_CpuCopy8(cb->data, &msg, sizeof(msg));
        switch (msg.kind) {
        case COMM_PORT_MSG_DATA:
            CommPort_OnHostData(cb, &msg);
            break;
        case COMM_PORT_MSG_ACK:
            FUN_0232ba7c(cb, &msg);
            break;
        case COMM_PORT_MSG_DONE:
            CommPort_OnTransferDone(cb, &msg);
            break;
        }
    }
}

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

void CommPort_OnPeerLeft(const WMPortRecvCallback *arg)
{
    if (G_023bd814.peer != arg->aid) {
        return;
    }
    G_023bd814.peer = COMM_PEER_NONE;
    if (G_023bd814.announceState != 0) {
        if (G_023bd814.controlPending != 0) {
            G_023bd814.announceState = 3;
        } else {
            G_023bd814.announceState = 0;
        }
    }
    G_023bd814.lastOffset = -1;
    CommRing_Clear(&G_023bd854);
    CommPort_HostNextAnnounce();
}

#define COMM_IND_CONNECTED    7
#define COMM_IND_DISCONNECTED 9

void CommPort_OnDataRecv(void *arg)
{
    const WMPortRecvCallback *cb = arg;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        switch (cb->state) {
        case COMM_IND_CONNECTED:
            break;
        case COMM_IND_PORT_RECV:
            CommPort_OnChunkRecv(cb);
            break;
        case COMM_IND_DISCONNECTED:
            CommPort_OnPeerLeft(cb);
            break;
        }
    }
}

void CommPort_AnnounceSend(void)
{
    CommPortMsg msg;

    msg.kind = COMM_PORT_MSG_DATA;
    msg.length = sizeof(msg);
    msg.sender = CommLink_GetAid();
    msg.target = COMM_AID_ALL;
    msg.size = G_023bd814.sendSize;
    msg.serial = CommLink_NextRandom();
    G_023bd814.serial = msg.serial;
    if (CommLink_GetAid() != 0) {
        MI_CpuCopy8(&msg, G_023bd814.buf_34, sizeof(msg));
        CommSendQueue_Add(COMM_PORT_CONTROL, G_023bd814.buf_34, sizeof(msg), 1, CommPort_OnSendDone);
    } else if (!CommRing_Push(&G_023bd864, &msg, sizeof(msg))) {
        Comm_DropLink();
        Comm_SetState(COMM_STATE_FAILED);
    } else if (G_023bd814.announceState == 0) {
        CommPort_HostNextAnnounce();
    }
}

#define COMM_PORT_BUSY_HOST     2

void CommPort_HostNextAnnounce(void)
{
    u32 saved = OS_DisableInterrupts();
    CommPortMsg *msg;
    u16 mask;

    if (!CommRing_IsEmpty(&G_023bd864) && G_023bd814.announceState == 0) {
        G_023bd814.announceState = COMM_PORT_BUSY_HOST;
        G_023bd814.lastOffset = -1;
        if (G_023bd814.controlPending) {
            OSi_TerminateAfterExitHook();
        }
        G_023bd814.controlPending = 1;
        CommRing_Pop(&G_023bd864, G_023bd814.buf_c, sizeof(CommPortMsg));
        OS_RestoreInterrupts(saved);

        ((CommPortMsg *)G_023bd814.buf_c)->kind = COMM_PORT_MSG_ACK;
        msg = (CommPortMsg *)G_023bd814.buf_c;
        if (msg->sender != 0) {
            mask = 1 << msg->sender;
            if ((Comm_GetStatusBuffer()->mp_readyBitmap & mask) == mask) {
                msg = (CommPortMsg *)G_023bd814.buf_c;
                G_023bd814.peer = msg->sender;
                G_023bd814.recvSize = msg->size;
                CommSendQueue_Add(COMM_PORT_CONTROL, msg, sizeof(CommPortMsg), COMM_AID_ALL, CommPort_OnSendDone);
                return;
            }
            G_023bd814.controlPending = 0;
            if (!CommRing_IsEmpty(&G_023bd864)) {
                G_023bd814.announceState = 0;
                CommPort_HostNextAnnounce();
                return;
            }
            G_023bd814.announceState = 0;
            G_023bd814.lastOffset = -1;
            return;
        }
        CommSendQueue_Add(COMM_PORT_CONTROL, msg, sizeof(CommPortMsg), COMM_AID_ALL, CommPort_OnSendDone);
        if (G_023bd814.sending == 1) {
            G_023bd814.sending = 2;
            G_023bd814.peer = 0;
            FUN_0232becc();
        }
        return;
    }
    OS_RestoreInterrupts(saved);
}

void CommPort_SendDone(u8 status)
{
    CommPortMsg msg;

    msg.kind = COMM_PORT_MSG_DONE;
    msg.length = sizeof(msg);
    msg.sender = CommLink_GetAid();
    msg.target = COMM_AID_ALL;
    msg.unk_c = status;
    MI_CpuCopy8(&msg, G_023bd814.buf_c, sizeof(msg));
    CommSendQueue_Add(COMM_PORT_CONTROL, G_023bd814.buf_c, sizeof(msg), 1, CommPort_OnSendDone);
}

// Completion of a data-port send (port 14 chunk or port 13 control message).

#define COMM_PACKET_PAYLOAD 0xac

void CommPort_OnSendDone(void *arg)
{
    const WMPortSendCallback *cb = arg;
    CommChunkHeader header;

    if (cb->port == COMM_PORT_DATA) {
        if (G_023bd814.relayBusy != 0) {
            G_023bd814.relayBusy = 0;
            if (CommRing_IsEmpty(&G_023bd854) != 0)
                return;
            G_023bd814.relayBusy = 1;
            CommRing_Pop(&G_023bd854, G_023bd814.buf_10, COMM_PACKET_PAYLOAD);
            MI_CpuCopy8(G_023bd814.buf_10, &header, sizeof(header));
            CommSendQueue_Add(COMM_PORT_DATA, G_023bd814.buf_10, COMM_PACKET_PAYLOAD, COMM_AID_ALL, CommPort_OnSendDone);
            return;
        }
        if (G_023bd814.sendSize == G_023bd814.sentSize && G_023bd814.sendSize != 0 &&
            CommLink_GetAid() == 0 && G_023bd814.sending == 2) {
            if (G_023bd814.onReceive != NULL)
                G_023bd814.onReceive(0, G_02369d04, G_023bd814.sendSize);
            if (G_023bd814.controlPending != 0)
                G_023bd814.announceState = 3;
            else
                G_023bd814.announceState = 0;
            G_023bd814.sending = 0;
            G_023bd814.sendSize = 0;
            G_023bd814.sentSize = 0;
            G_023bd814.lastOffset = -1;
            CommPort_HostNextAnnounce();
            return;
        }
        if (CommLink_GetAid() == 0) {
            MI_CpuCopy8(cb->data, &header, sizeof(header));
            G_023bd814.lastOffset = header.offset;
        }
        FUN_0232becc();
        return;
    }

    if (cb->port != COMM_PORT_CONTROL)
        return;
    if (cb->data != G_023bd814.buf_c)
        return;
    G_023bd814.controlPending = 0;
    if (G_023bd814.announceState != 3)
        return;
    if (CommLink_GetAid() != 0)
        return;
    G_023bd814.announceState = 0;
    CommPort_HostNextAnnounce();
}
