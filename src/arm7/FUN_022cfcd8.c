// decomp: module=arm7 addr=0x022cfcd8 name=FUN_022cfcd8
// flags: -noThumb
#include "include/wm_sp_arm7.h"

// Creates the two wm_sp alarms (OS_CreateAlarm on the OSAlarms at 0x03807204
// and 0x038071d8).
void FUN_022cfcd8(void)
{
    FUN_037cabc0((OSAlarm *)0x03807204);
    FUN_037cabc0((OSAlarm *)0x038071d8);
}
