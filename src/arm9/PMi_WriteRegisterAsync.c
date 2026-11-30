// decomp: module=unk_autoload_0 addr=0x02322800 name=PMi_WriteRegisterAsync
#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/nitro/spi/pm.h"

u32 PMi_WriteRegisterAsync(u16 registerAddr, u16 data, PMCallback callback, void *arg)
{
    return PM_SendUtilityCommandAsync(0x14, (u16)((registerAddr << 8) | (u8)data), NULL, callback, arg);
}
