// decomp: module=unk_autoload_0 addr=0x02329a3c name=Comm_GetBeaconMemberCount
#include "include/game_common.h"

#pragma thumb on

void FUN_02337584(const void *src, void *dest, u32 size);

u8 Comm_GetBeaconMemberCount(const u8 *beacon)
{
    u8 info[8];

    if (beacon != NULL) {
        FUN_02337584(beacon + 0x70, info, sizeof(info));
        return info[5];
    }
    return 0;
}
