// decomp: module=unk_autoload_0 addr=0x0232bb1c name=CommPort_OnControlRecv
#include "include/comm_state.h"
#include "include/nitro/mi/memory.h"

#pragma thumb on

#define COMM_IND_PORT_RECV 0x15

BOOL Comm_HandleRequest(void);
void CommPort_OnHostData(const WMPortRecvCallback *arg, const CommPortMsg *msg);
void FUN_0232ba7c(const WMPortRecvCallback *arg, const CommPortMsg *msg);
void CommPort_OnTransferDone(const WMPortRecvCallback *arg, const CommPortMsg *msg);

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
