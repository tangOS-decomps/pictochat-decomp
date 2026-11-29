// decomp: module=unk_autoload_0 addr=0x0232bb1c name=CommPort_OnControlRecv
#include "include/comm_state.h"

#pragma thumb on

#define COMM_IND_PORT_RECV 0x15

BOOL Comm_HandleRequest(void);
void FUN_02337584(const void *src, void *dest, u32 size);
void CommPort_OnHostData(const CommPortRecvArg *arg, const CommPortMsg *msg);
void FUN_0232ba7c(const CommPortRecvArg *arg, const CommPortMsg *msg);
void CommPort_OnTransferDone(const CommPortRecvArg *arg, const CommPortMsg *msg);

void CommPort_OnControlRecv(const CommPortRecvArg *arg)
{
    CommPortMsg peek;
    CommPortMsg msg;

    if (Comm_HandleRequest()) {
        return;
    }
    if (arg->result == 0 && arg->length != 0 && arg->state == COMM_IND_PORT_RECV) {
        FUN_02337584(arg->data, &peek, sizeof(peek));
    }
    if (arg->result == 0 && arg->length != 0 && arg->state == COMM_IND_PORT_RECV) {
        FUN_02337584(arg->data, &msg, sizeof(msg));
        switch (msg.kind) {
        case COMM_PORT_MSG_DATA:
            CommPort_OnHostData(arg, &msg);
            break;
        case COMM_PORT_MSG_ACK:
            FUN_0232ba7c(arg, &msg);
            break;
        case COMM_PORT_MSG_DONE:
            CommPort_OnTransferDone(arg, &msg);
            break;
        }
    }
}
