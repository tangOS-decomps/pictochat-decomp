// decomp: module=unk_autoload_0 addr=0x02339794 name=PM_GetLCDPower
// TRUE while the LCDs are powered (POWCNT bit 0).

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

#define REG_POWCNT   (*(volatile u16 *)0x04000304)
#define GX_POWER_LCD 0x0001

BOOL PM_GetLCDPower(void)
{
    return (REG_POWCNT & GX_POWER_LCD) ? TRUE : FALSE;
}
