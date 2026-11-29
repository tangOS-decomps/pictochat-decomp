// decomp: module=arm7 addr=0x022c7ba0 name=SND_StopIntervalTimer
// flags: -O4,s
#include "include/nitro/snd/snd.h"

#pragma thumb on

extern unsigned char G_03805344[];
extern void FUN_037fe090(void *alarm);  /* OS_CancelAlarm (WRAM) */

void SND_StopIntervalTimer(void)
{
    FUN_037fe090(G_03805344);
}
