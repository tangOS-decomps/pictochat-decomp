// decomp: module=arm7 addr=0x022d98d8 name=WlIntr_Enable
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Installs the wireless interrupt handler (WlIntr_Dispatch, at its WRAM run
// address 0x037f9614) for OS_IE_WIFI and unmasks that interrupt.
// WlIntr_Disable undoes it.
void WlIntr_Enable(void)
{
    FUN_037c8f18(OS_IE_WIFI, FUN_037f9614);
    FUN_037c904c(OS_IE_WIFI);
}
