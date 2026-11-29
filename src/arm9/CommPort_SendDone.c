// decomp: module=unk_autoload_0 addr=0x0232be80 name=CommPort_SendDone
#include "include/comm_state.h"

#pragma thumb on

#define COMM_PORT_CONTROL 13

u16 CommLink_GetAid(void);
void FUN_02337584(const void *src, void *dest, u32 size);
void CommSendQueue_Add(int port, void *data, u32 size, u16 aidMask, void (*callback)(void *arg));
void CommPort_OnSendDone(void *arg);

void CommPort_SendDone(u8 status)
{
    CommPortMsg msg;

    msg.kind = COMM_PORT_MSG_DONE;
    msg.length = sizeof(msg);
    msg.sender = CommLink_GetAid();
    msg.target = 0xffff;
    msg.unk_c = status;
    FUN_02337584(&msg, G_023bd814.buf_c, sizeof(msg));
    CommSendQueue_Add(COMM_PORT_CONTROL, G_023bd814.buf_c, sizeof(msg), 1, CommPort_OnSendDone);
}
