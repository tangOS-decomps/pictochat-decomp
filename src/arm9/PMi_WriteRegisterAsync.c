// decomp: module=unk_autoload_0 addr=0x02322800 name=PMi_WriteRegisterAsync
#pragma optimize_for_size on
#include "include/game_common.h"

extern void PM_SendUtilityCommandAsync(int tag, u16 data, int unk, int arg2, int arg3);

void PMi_WriteRegisterAsync(int command, int param, int arg2, int arg3)
{
    PM_SendUtilityCommandAsync(0x14, (u16)((command << 8) | (u8)param), 0, arg2, arg3);
}
