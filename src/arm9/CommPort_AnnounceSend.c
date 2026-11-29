// decomp: module=unk_autoload_0 addr=0x0232bcfc name=CommPort_AnnounceSend
#include "include/comm_state.h"

#pragma thumb on

u16 CommLink_GetAid(void);
u32 CommLink_NextRandom(void);
void FUN_02337584(const void *src, void *dest, u32 size);
void CommSendQueue_Add(int port, void *data, u32 size, u16 aidMask, void (*callback)(void *arg));
void CommPort_OnSendDone(void *arg);
BOOL CommRing_Push(CommRing *ring, const void *src, u32 size);
void Comm_DropLink(void);
void Comm_SetState(int state);
void CommPort_HostNextAnnounce(void);

void CommPort_AnnounceSend(void)
{
    CommPortMsg msg;

    msg.kind = COMM_PORT_MSG_DATA;
    msg.length = sizeof(msg);
    msg.sender = CommLink_GetAid();
    msg.target = 0xffff;
    msg.size = G_023bd814.sendSize;
    msg.serial = CommLink_NextRandom();
    G_023bd814.unk_4 = msg.serial;
    if (CommLink_GetAid() != 0) {
        FUN_02337584(&msg, G_023bd814.buf_34, sizeof(msg));
        CommSendQueue_Add(13, G_023bd814.buf_34, sizeof(msg), 1, CommPort_OnSendDone);
    } else if (!CommRing_Push(&G_023bd864, &msg, sizeof(msg))) {
        Comm_DropLink();
        Comm_SetState(12);
    } else if (G_023bd814.unk_38 == 0) {
        CommPort_HostNextAnnounce();
    }
}
