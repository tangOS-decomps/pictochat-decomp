// decomp: module=unk_autoload_0 addr=0x02329b70 name=Comm_OnBeginRequest
#include "include/comm_state.h"

#pragma thumb on

void Comm_ClearBusy(void);
void Comm_SetState(int state);
int Comm_EndWM(void);
void Comm_BeginRequest(CommCallback callback, BOOL force);

#define COMM_RETRY_LIMIT 16

void Comm_OnBeginRequest(const CommCallbackArg *arg)
{
    G_023bd5e0.request = 0;
    Comm_ClearBusy();
    if (arg->result == 0) {
        G_023bd5e0.retryCount = 0;
        Comm_SetState(1);
        if (G_023bd5e0.unk_8 == 0 || G_023bd5e0.unk_8 == 11) {
            Comm_EndWM();
        }
    } else {
        G_023bd5e0.retryCount++;
        if (G_023bd5e0.retryCount > COMM_RETRY_LIMIT) {
            Comm_SetState(14);
        } else {
            Comm_BeginRequest((CommCallback)Comm_OnBeginRequest, TRUE);
        }
    }
}
