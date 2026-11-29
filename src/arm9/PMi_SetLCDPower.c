// decomp: module=unk_autoload_0 addr=0x023396c0 name=PMi_SetLCDPower
// Powers both LCDs on or off and sets the power LED to match. The LCDs must
// stay off for a few frames before they may come back (unless skip is set),
// and the amp is muted while they are off.

#include "include/pm.h"

#pragma thumb on

#define REG_POWCNT          (*(volatile u16 *)0x04000304)
#define GX_POWER_LCD        0x0001

#define PM_LCD_POWER_OFF    0
#define PM_LCD_POWER_ON     1
#define PM_AMP_OFF          0

// Frames the LCDs must stay off, and stay on before going off again.
#define PMi_LCD_OFF_FRAMES  7
#define PMi_LCD_ON_FRAMES   2

void OS_WaitVBlankIntr(void);
u32 PM_SetLEDAsync(PMLEDStatus status, PMCallback callback, void *arg);
u32 PM_SetLED(PMLEDStatus status);
u32 PM_SetAmp(u32 sw);

BOOL PMi_SetLCDPower(u32 sw, PMLEDStatus led, BOOL skip, BOOL isSync)
{
    switch (sw) {
    case PM_LCD_POWER_ON:
        if (!skip && (u32)(HW_VBLANK_COUNT - G_023c3564.lcdOffCount) <= PMi_LCD_OFF_FRAMES) {
            return FALSE;
        }
        if (led != PM_LED_NONE) {
            if (isSync) {
                while (PM_SetLED(led) != PM_RESULT_SUCCESS) {
                }
            } else {
                while (PM_SetLEDAsync(led, NULL, NULL) != PM_RESULT_SUCCESS) {
                }
            }
        }
        REG_POWCNT = (u16)(REG_POWCNT | GX_POWER_LCD);
        while (PM_SetAmp(G_023c3564.amp) != PM_RESULT_SUCCESS) {
        }
        break;

    case PM_LCD_POWER_OFF: {
        u16 powcnt;

        while (PM_SetAmp(PM_AMP_OFF) != PM_RESULT_SUCCESS) {
        }
        if ((u32)(HW_VBLANK_COUNT - G_023c3564.lcdOnCount) <= PMi_LCD_ON_FRAMES) {
            OS_WaitVBlankIntr();
            OS_WaitVBlankIntr();
        }
        powcnt = REG_POWCNT;
        REG_POWCNT = (u16)(powcnt & ~GX_POWER_LCD);
        G_023c3564.lcdOffCount = HW_VBLANK_COUNT;
        if (led != PM_LED_NONE) {
            if (isSync) {
                PM_SetLED(led);
            } else {
                PM_SetLEDAsync(led, NULL, NULL);
            }
        }
        break;
    }
    }
    return TRUE;
}
