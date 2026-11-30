// flags: -O4,p
#include "include/game_common.h"
#include "include/nitro/spi/pm.h"

#pragma push
#pragma optimize_for_size on

u32 PMi_WriteRegisterAsync(u16 registerAddr, u16 data, PMCallback callback, void *arg)
{
    return PM_SendUtilityCommandAsync(0x14, (u16)((registerAddr << 8) | (u8)data), NULL, callback, arg);
}
#pragma pop
