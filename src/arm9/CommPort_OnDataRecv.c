// decomp: module=unk_autoload_0 addr=0x0232bccc name=CommPort_OnDataRecv
#include "include/comm_state.h"

#pragma thumb on

#define COMM_IND_CONNECTED    7
#define COMM_IND_DISCONNECTED 9
#define COMM_IND_PORT_RECV    0x15

BOOL Comm_HandleRequest(void);
void FUN_0232bb9c(const CommPortRecvArg *arg);
void CommPort_OnPeerLeft(const CommPortRecvArg *arg);

void CommPort_OnDataRecv(const CommPortRecvArg *arg)
{
    if (Comm_HandleRequest()) {
        return;
    }
    if (arg->result == 0) {
        switch (arg->state) {
        case COMM_IND_CONNECTED:
            break;
        case COMM_IND_PORT_RECV:
            FUN_0232bb9c(arg);
            break;
        case COMM_IND_DISCONNECTED:
            CommPort_OnPeerLeft(arg);
            break;
        }
    }
}
