// decomp: module=unk_autoload_0 addr=0x0232be80 name=CommPort_SendDone
#include "include/comm_link.h"
#include "include/comm_send_queue.h"
#include "include/comm_port.h"
#include "include/nitro/mi/memory.h"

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
