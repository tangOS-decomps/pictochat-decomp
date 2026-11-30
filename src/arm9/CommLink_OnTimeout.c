#include "include/comm_link.h"

void CommLink_OnTimeout(void *arg)
{
    if (G_023bd698.timerArmed != 0 && Comm_GetState() == 4) {
        Comm_SetState(2);
        Comm_BeginRequest(Comm_OnLinkClosed, FALSE);
    }
    CommLink_CancelTimer();
}
