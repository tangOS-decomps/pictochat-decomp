// decomp: module=unk_autoload_0 addr=0x02329780 name=FUN_02329780
#include "include/comm_state.h"

#pragma thumb on
#pragma optimize_for_size on

void FUN_02329858(void);
void Comm_Release(void);
void FUN_02329bd8(int unk);

void FUN_02329780(void)
{
    G_023bd5e0.unk_8 = FALSE;
    if (FUN_0232996c() == 1 || (FUN_0232996c() >= 12 && FUN_0232996c() != 14)) {
        FUN_02329858();
        return;
    }
    if (FUN_0232996c() == 11) {
        Comm_Release();
        FUN_02329bd8(0);
        return;
    }
    if (FUN_0232996c() != 0 && FUN_0232996c() < 12) {
        G_023bd5e0.request = 2;
    }
}
