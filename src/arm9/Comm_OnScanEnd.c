// decomp: module=unk_autoload_0 addr=0x0232a18c name=Comm_OnScanEnd
#include "include/comm_channel.h"
#include "include/comm_state.h"

BOOL Comm_JoinBestHost(void);

void Comm_OnScanEnd(void *arg)
{
    const WMCallback *cb = arg;
    BOOL joined;

    if (Comm_HandleRequest()) {
        return;
    }
    if (cb->errcode == 0) {
        joined = FALSE;
        Comm_SetState(1);
        if (G_023bd60c.joinWaitEnded != 0
            && CommChannel_GetHostCount(&G_023bd60c.entries[G_023bd60c.room]) > 0) {
            joined = Comm_JoinBestHost();
        }
        if (G_023bd60c.unk_8 != 0 && !joined) {
            Comm_StartHost(1);
        }
    } else {
        Comm_SetState(COMM_STATE_FAILED);
    }
}
