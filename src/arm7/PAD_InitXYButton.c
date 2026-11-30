// decomp: module=arm7 addr=0x022c720c name=PAD_InitXYButton
// flags: -O4,s
#include "include/os_wram_arm7.h"
#include "include/nitro/pad/pad.h"

// Arms the X/Y button polling alarm: only if the tick and the alarm system are
// both up and the alarm is not armed yet does it create the alarm and
// schedule PADi_XYButtonAlarmHandler (run address 0x037fed40) to fire every
// 0x82e ticks, starting 0x82e ticks from now. Returns TRUE when the alarm was
// armed, FALSE otherwise.

#pragma thumb on

extern BOOL G_03805228;     // the alarm is armed
extern OSAlarm G_0380522c;  // the polling alarm

BOOL PAD_InitXYButton(void)
{
    if (FUN_022c7274() == FALSE || FUN_022c7280() == FALSE) {
        return FALSE;
    }
    if (G_03805228 != FALSE) {
        return FALSE;
    }
    FUN_022c728c(&G_0380522c);
    FUN_022c72a4(&G_0380522c, FUN_022c7298() + 0x82e, 0x82e,
                 FUN_037fed40, 0);
    G_03805228 = TRUE;
    return TRUE;
}
