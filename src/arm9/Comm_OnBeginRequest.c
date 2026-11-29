// decomp: module=unk_autoload_0 addr=0x02329b70 name=Comm_OnBeginRequest
#include "include/comm_state.h"

#pragma thumb on

void FUN_02329bcc(void);
void FUN_02329bd8(int state);
int FUN_02329ad4(void);
void Comm_BeginRequest(CommCallback callback, BOOL force);

#define COMM_RETRY_LIMIT 16

void Comm_OnBeginRequest(const CommCallbackArg *arg)
{
    G_023bd5e0.request = 0;
    FUN_02329bcc();
    if (arg->result == 0) {
        G_023bd5e0.retryCount = 0;
        FUN_02329bd8(1);
        if (G_023bd5e0.unk_8 == 0 || G_023bd5e0.unk_8 == 11) {
            FUN_02329ad4();
        }
    } else {
        G_023bd5e0.retryCount++;
        if (G_023bd5e0.retryCount > COMM_RETRY_LIMIT) {
            FUN_02329bd8(14);
        } else {
            Comm_BeginRequest((CommCallback)Comm_OnBeginRequest, TRUE);
        }
    }
}
