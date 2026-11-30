// decomp: module=unk_autoload_0 addr=0x02329780 name=Comm_ScheduleEnd
#include "include/comm_state.h"

#pragma optimize_for_size on

void Comm_ScheduleEnd(void)
{
    G_023bd5e0.endMode = FALSE;
    if (Comm_GetState() == 1 || (Comm_GetState() >= COMM_STATE_FAILED && Comm_GetState() != COMM_STATE_ENDED)) {
        Comm_RequestEnd();
        return;
    }
    if (Comm_GetState() == 11) {
        Comm_Release();
        Comm_SetState(0);
        return;
    }
    if (Comm_GetState() != 0 && Comm_GetState() < COMM_STATE_FAILED) {
        G_023bd5e0.request = 2;
    }
}
