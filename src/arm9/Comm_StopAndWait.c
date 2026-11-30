#include "include/comm_state.h"

#pragma optimize_for_size on

#define COMM_STATE_IDLE 0
#define COMM_STATE_STOPPED 11

void Comm_StopAndWait(void)
{
    if (Comm_GetState() == COMM_STATE_STOPPED) {
        return;
    }
    Comm_LeaveRoom();
    Comm_WaitForReady(1);
    if (Comm_GetState() == COMM_STATE_IDLE) {
        return;
    }
    Comm_RequestStop();
    while (Comm_GetState() != COMM_STATE_STOPPED) {
    }
}
