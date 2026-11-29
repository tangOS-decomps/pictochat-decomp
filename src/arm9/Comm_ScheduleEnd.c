// decomp: module=unk_autoload_0 addr=0x02329780 name=Comm_ScheduleEnd
#include "include/comm_state.h"

#pragma thumb on
#pragma optimize_for_size on

void Comm_RequestEnd(void);
void Comm_Release(void);
void Comm_SetState(int unk);

void Comm_ScheduleEnd(void)
{
    G_023bd5e0.endMode = FALSE;
    if (Comm_GetState() == 1 || (Comm_GetState() >= 12 && Comm_GetState() != 14)) {
        Comm_RequestEnd();
        return;
    }
    if (Comm_GetState() == 11) {
        Comm_Release();
        Comm_SetState(0);
        return;
    }
    if (Comm_GetState() != 0 && Comm_GetState() < 12) {
        G_023bd5e0.request = 2;
    }
}
