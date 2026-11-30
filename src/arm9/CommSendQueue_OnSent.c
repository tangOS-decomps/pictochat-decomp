// decomp: module=unk_autoload_0 addr=0x0232c1e0 name=CommSendQueue_OnSent
#include "include/comm_send_queue.h"

/* WM_SetMPDataToPortEx completion for the send CommSendQueue_Pump started.
   The send's arg is the completion callback the sender queued. */
void CommSendQueue_OnSent(void *arg)
{
    WMPortSendCallback *cb = arg;

    if (cb->errcode == WM_ERRCODE_SUCCESS) {
        G_023bd874 = FALSE;
        if (cb->arg != NULL) {
            ((WMCallbackFunc)cb->arg)(cb);
        }
        if (!G_023bd874) {
            CommSendQueue_Pump();
        }
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}
