// decomp: module=unk_autoload_0 addr=0x02329228 name=Comm_CanSend
#include "include/game_common.h"

#pragma thumb on
#pragma optimize_for_size on

int FUN_0232996c(void);
BOOL FUN_0232b95c(void);

BOOL Comm_CanSend(void)
{
    if (FUN_0232996c() == 6 || FUN_0232996c() == 7) {
        return FUN_0232b95c();
    }
    if (FUN_0232996c() == 3 || FUN_0232996c() == 4 || FUN_0232996c() == 5 ||
        FUN_0232996c() == 8 || FUN_0232996c() == 2) {
        return TRUE;
    }
    return FALSE;
}
