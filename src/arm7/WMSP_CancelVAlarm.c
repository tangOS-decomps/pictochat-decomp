// decomp: module=arm7 addr=0x022d3bd4 name=WMSP_CancelVAlarm
// flags: -noThumb
#include "include/wm_sp_arm7.h"

void WMSP_CancelVAlarm(void)
{
    FUN_037fe508(&wmspVAlarm);
}
