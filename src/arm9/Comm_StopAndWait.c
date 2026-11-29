// decomp: module=unk_autoload_0 addr=0x023297d8 name=Comm_StopAndWait
#include "include/comm_state.h"

#pragma thumb on
#pragma optimize_for_size on

#define COMM_STATE_IDLE 0
#define COMM_STATE_STOPPED 11

void Comm_LeaveRoom(void);
void Comm_WaitForReady(int unk);
void Comm_RequestStop(void);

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
