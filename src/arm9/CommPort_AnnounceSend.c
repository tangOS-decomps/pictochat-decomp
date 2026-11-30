// decomp: module=unk_autoload_0 addr=0x0232bcfc name=CommPort_AnnounceSend
#include "include/comm_ring.h"
#include "include/comm_link.h"
#include "include/comm_port.h"
#include "include/comm_send_queue.h"
#include "include/nitro/mi/memory.h"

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
