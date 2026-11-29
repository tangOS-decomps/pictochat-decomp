// decomp: module=unk_autoload_0 addr=0x0232bf8c name=CommPort_OnSendDone
#include "include/comm_state.h"
#include "include/nitro/mi/memory.h"

// Completion of a data-port send (port 14 chunk or port 13 control message).

#define COMM_PORT_CONTROL   13
#define COMM_PORT_RELAY     14
#define COMM_AID_ALL        0xffff
#define COMM_PACKET_PAYLOAD 0xac

extern char *G_02369d04;

BOOL CommRing_IsEmpty(CommRing *ring);
BOOL CommRing_Pop(CommRing *ring, void *dest, u32 size);
void CommSendQueue_Add(int port, void *data, u32 size, u16 aidMask, void (*callback)(void *arg));
u16 CommLink_GetAid(void);
void CommPort_HostNextAnnounce(void);
void FUN_0232becc(void);

void CommPort_OnSendDone(void *arg)
{
    const WMPortSendCallback *cb = arg;
    CommChunkHeader header;

    if (cb->port == COMM_PORT_RELAY) {
        if (G_023bd814.relayBusy != 0) {
            G_023bd814.relayBusy = 0;
            if (CommRing_IsEmpty(&G_023bd854) != 0)
                return;
            G_023bd814.relayBusy = 1;
            CommRing_Pop(&G_023bd854, G_023bd814.buf_10, COMM_PACKET_PAYLOAD);
            MI_CpuCopy8(G_023bd814.buf_10, &header, sizeof(header));
            CommSendQueue_Add(COMM_PORT_RELAY, G_023bd814.buf_10, COMM_PACKET_PAYLOAD, COMM_AID_ALL, CommPort_OnSendDone);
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
