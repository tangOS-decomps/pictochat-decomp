// decomp: module=unk_autoload_0 addr=0x0232aa8c name=FUN_0232aa8c
#include "include/comm_state.h"

int Comm_GetState(void);
void Comm_SetState(int state);
void Comm_BeginRequest(void (*callback)(const CommCallbackArg *arg), BOOL force);
void Comm_OnLinkClosed(const CommCallbackArg *arg);
void CommLink_CancelTimer(void);

void FUN_0232aa8c(void *arg)
{
    if (G_023bd698.unk_54 != 0 && Comm_GetState() == 4) {
        Comm_SetState(2);
        Comm_BeginRequest(Comm_OnLinkClosed, FALSE);
    }
    CommLink_CancelTimer();
}
