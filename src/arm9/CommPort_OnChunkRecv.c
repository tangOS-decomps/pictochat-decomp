// decomp: module=unk_autoload_0 addr=0x0232bb9c name=CommPort_OnChunkRecv
#include "include/comm_state.h"

#pragma thumb on

#define COMM_PORT_RELAY     14
#define COMM_AID_ALL        0xffff
#define COMM_PEER_NONE      0xffff

/* Header in front of every data chunk. */
typedef struct {
    u32 unk_0;
    u8 sender;          /* 0x04 */
    u8 unk_5;
    u8 size;            /* 0x06: payload bytes after the header */
    u8 last;            /* 0x07: 1 on the final chunk */
    u32 offset;         /* 0x08: payload position in the message */
} CommChunkHeader;

u16 CommLink_GetAid(void);
void FUN_02337584(const void *src, void *dest, u32 size);
void CommSendQueue_Add(int port, void *data, u32 size, u16 aidMask, void (*callback)(void *arg));
void CommPort_OnSendDone(void *arg);
BOOL CommRing_Push(CommRing *ring, const void *src, u32 size);
void Comm_DropLink(void);
void Comm_SetState(int state);
void CommPort_SendDone(int unk);

void CommPort_OnChunkRecv(const CommPortRecvArg *arg)
{
    CommChunkHeader header;

    if (arg->length == 0) {
        return;
    }
    FUN_02337584(arg->data, &header, sizeof(header));
    FUN_02337584((u8 *)arg->data + sizeof(header), G_023bd814.buf_30 + header.offset, header.size);

    if (CommLink_GetAid() == 0) {
        if (G_023bd814.unk_20 == header.offset) {
            return;
        }
        G_023bd814.unk_20 = header.offset;
        if (G_023bd814.unk_24 == 0) {
            G_023bd814.unk_24 = 1;
            FUN_02337584(arg->data, G_023bd814.buf_10, arg->length);
            CommSendQueue_Add(COMM_PORT_RELAY, G_023bd814.buf_10, arg->length, COMM_AID_ALL, CommPort_OnSendDone);
            return;
        }
        if (!CommRing_Push(&G_023bd854, arg->data, arg->length)) {
            Comm_DropLink();
            Comm_SetState(12);
        }
        return;
    }

    G_023bd814.unk_20 = header.offset;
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
        G_023bd814.onReceive(G_023bd814.peer, G_023bd814.buf_30, G_023bd814.unk_18);
    }
    G_023bd814.peer = COMM_PEER_NONE;
    G_023bd814.unk_20 = -1;
}
