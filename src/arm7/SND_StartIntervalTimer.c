// decomp: module=arm7 addr=0x022c7b60 name=SND_StartIntervalTimer
// flags: -O4,s
// Arms the sound alarm to first fire 0x10000 ticks from now and then repeat
// every 0xaa8 ticks, with a null user argument. FUN_022c7298 / FUN_022c72a4
// are the Thumb->ARM veneers to OS_GetTick and OS_SetPeriodicAlarm. The
// handler pool word is the odd Thumb address 0x037ff65d (SNDi_AlarmCallback
// at its run address), spelled as a literal here so the pool reproduces
// exactly rather than going through a relocation.
// NOTE: verify with --size 0x40, not funcs.json's 0x32 - the stated size
// excludes the 2-byte alignment nop and the three trailing pool words.
#include "include/nitro/snd/snd.h"
#include "include/snd_main_arm7.h"
#include "include/os_wram_arm7.h"

#pragma thumb on

void SND_StartIntervalTimer(void)
{
    FUN_022c72a4(&SNDi_Alarm, FUN_022c7298() + 0x10000, 0xaa8,
                 (OSAlarmHandler)0x037ff65d, 0);
}
