// decomp: module=unk_autoload_0 addr=0x0232b124 name=Comm_OnDataEvent
#include "include/comm_link.h"
#include "include/comm_send_queue.h"

/* Data-sharing event codes (WM_STATECODE_*). */
#define COMM_EVENT_MP_START    10
#define COMM_EVENT_MPEND_IND   11
#define COMM_EVENT_MP_IND      12
#define COMM_EVENT_MPACK_IND   13

void FUN_0232a7c4(void);

void Comm_OnDataEvent(void *arg)
{
    const WMStartMPCallback *cb = arg;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        switch (cb->state) {
        case COMM_EVENT_MP_START:
            G_023bd698.unk_1c = 0;
            if (G_023bd698.aid == 0) {
                FUN_0232a648(0, Comm_GetStatusBuffer()->MacAddress);
                if (Comm_GetState() == 8) {
                    Comm_SetState(10);
                }
            } else {
                if (Comm_GetState() == 8) {
                    Comm_SetState(9);
                }
                FUN_0232a7c4();
            }
            break;
        case COMM_EVENT_MPEND_IND:
            CommLink_CheckLeaving();
            if (CommSendQueue_IsIdle()) {
                CommLink_SendKeepAlive();
            }
            break;
        case COMM_EVENT_MP_IND:
            CommLink_CheckLeaving();
            break;
        case COMM_EVENT_MPACK_IND:
            break;
        }
    } else if (cb->errcode != 9 && cb->errcode != 13 && cb->errcode != 15) {
        Comm_SetState(COMM_STATE_FAILED);
    }
}
