// decomp: module=unk_autoload_0 addr=0x02329734 name=Comm_ScheduleReset
#include "include/comm_state.h"

#pragma optimize_for_size on

void Comm_ScheduleReset(void)
{
    G_023bd5e0.endMode = TRUE;
    if (Comm_GetState() == 1 || (Comm_GetState() >= COMM_STATE_FAILED && Comm_GetState() != COMM_STATE_ENDED)) {
        Comm_RequestReset();
        return;
    }
    if (Comm_GetState() != 0 && Comm_GetState() != 11 && Comm_GetState() < COMM_STATE_FAILED) {
        G_023bd5e0.request = 1;
    }
}
