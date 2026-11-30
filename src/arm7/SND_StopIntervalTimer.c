// flags: -O4,s
#include "include/nitro/snd/snd.h"
#include "include/snd_main_arm7.h"
#include "include/os_wram_arm7.h"

#pragma thumb on

void SND_StopIntervalTimer(void)
{
    FUN_037fe090(&SNDi_Alarm);
}
