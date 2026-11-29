// decomp: module=unk_autoload_0 addr=0x02322800 name=FUN_02322800
#pragma optimize_for_size on
#include "include/game_common.h"

extern void FUN_02339250(int tag, u16 data, int unk, int arg2, int arg3);

void FUN_02322800(int command, int param, int arg2, int arg3)
{
    FUN_02339250(0x14, (u16)((command << 8) | (u8)param), 0, arg2, arg3);
}
