// decomp: module=unk_autoload_0 addr=0x0232bd8c name=CommPort_HostNextAnnounce
#include "include/comm_state.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"

#pragma thumb on

#define COMM_PORT_ANNOUNCE      13
#define COMM_AID_ALL            0xffff
#define COMM_PORT_BUSY_HOST     2

typedef struct {
    u8 unk_0[0x86];
    u16 connectedMask;      /* 0x86: bit n set while child aid n is linked */
} CommStatus;

BOOL CommRing_IsEmpty(CommRing *ring);
BOOL CommRing_Pop(CommRing *ring, void *dest, u32 size);
CommStatus *Comm_GetStatusBuffer(void);
void CommSendQueue_Add(int port, void *data, u32 size, u16 aidMask, void (*callback)(void *arg));
void CommPort_OnSendDone(void *arg);
void FUN_0232becc(void);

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
            if ((Comm_GetStatusBuffer()->connectedMask & mask) == mask) {
                msg = (CommPortMsg *)G_023bd814.buf_c;
                G_023bd814.peer = msg->sender;
                G_023bd814.unk_18 = msg->size;
                CommSendQueue_Add(COMM_PORT_ANNOUNCE, msg, sizeof(CommPortMsg), COMM_AID_ALL, CommPort_OnSendDone);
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
        CommSendQueue_Add(COMM_PORT_ANNOUNCE, msg, sizeof(CommPortMsg), COMM_AID_ALL, CommPort_OnSendDone);
        if (G_023bd814.sending == 1) {
            G_023bd814.sending = 2;
            G_023bd814.peer = 0;
            FUN_0232becc();
        }
        return;
    }
    OS_RestoreInterrupts(saved);
}

