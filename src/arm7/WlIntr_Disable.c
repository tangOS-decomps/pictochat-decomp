// decomp: module=arm7 addr=0x022d98fc name=WlIntr_Disable
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Masks OS_IE_WIFI and removes the wireless interrupt handler that
// WlIntr_Enable installed.
void WlIntr_Disable(void)
{
    FUN_037c9084(OS_IE_WIFI);
    FUN_037c8f18(OS_IE_WIFI, 0);
}
