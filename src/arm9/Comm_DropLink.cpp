//cpp
// decomp: module=unk_autoload_0 addr=0x0232a480 name=Comm_DropLink
#include "include/comm_state.h"

#pragma thumb on

namespace IRQ {
u32 Disable();
void Restore(u32 saved);
}

extern "C" {

void OS_CancelAlarm(void *alarm);
void FUN_02329d0c(int unk);
void FUN_0232b1c0(void);
int Comm_GetState(void);

void Comm_DropLink(void)
{
    u32 saved;

    if (Comm_GetState() == 7) {
        saved = IRQ::Disable();
        G_023bd698.unk_14 = 0;
        OS_CancelAlarm(G_023bd728);
        FUN_02329d0c(0);
        G_023bd698.leaveRequested = 1;
        G_023bd698.unk_2c = 0;
        IRQ::Restore(saved);
        G_023bd698.leaving = 1;
        FUN_0232b1c0();
    }
}

}
