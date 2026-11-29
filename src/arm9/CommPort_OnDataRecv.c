// decomp: module=unk_autoload_0 addr=0x0232bccc name=CommPort_OnDataRecv
#include "include/comm_state.h"

#pragma thumb on

#define COMM_IND_CONNECTED    7
#define COMM_IND_DISCONNECTED 9
#define COMM_IND_PORT_RECV    0x15

BOOL Comm_HandleRequest(void);
void CommPort_OnChunkRecv(const WMPortRecvCallback *arg);
void CommPort_OnPeerLeft(const WMPortRecvCallback *arg);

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
