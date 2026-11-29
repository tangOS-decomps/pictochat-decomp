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
    if (Comm_GetState() == 1 || (Comm_GetState() >= 12 && Comm_GetState() != 14)) {
        FUN_02329858();
        return;
    }
    if (Comm_GetState() == 11) {
        Comm_Release();
        FUN_02329bd8(0);
        return;
    }
    if (Comm_GetState() != 0 && Comm_GetState() < 12) {
        G_023bd5e0.request = 2;
    }
}
