// decomp: module=unk_autoload_0 addr=0x02329734 name=FUN_02329734
#include "include/comm_state.h"

#pragma thumb on
#pragma optimize_for_size on

void FUN_023298c0(void);

void FUN_02329734(void)
{
    G_023bd5e0.unk_8 = TRUE;
    if (FUN_0232996c() == 1 || (FUN_0232996c() >= 12 && FUN_0232996c() != 14)) {
        FUN_023298c0();
        return;
    }
    if (FUN_0232996c() != 0 && FUN_0232996c() != 11 && FUN_0232996c() < 12) {
        G_023bd5e0.request = 1;
    }
}
