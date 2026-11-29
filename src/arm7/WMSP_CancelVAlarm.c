// decomp: module=arm7 addr=0x022d3bd4 name=WMSP_CancelVAlarm
// flags: -noThumb
#include "include/nitro/wm/wm_sp.h"

extern int func_037fe508(void *alarm);

int WMSP_CancelVAlarm(void)
{
    void *alarm = (void *)0x03807230;
    return func_037fe508(alarm);
}
