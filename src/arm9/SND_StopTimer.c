// decomp: module=unk_autoload_0 addr=0x02337784 name=SND_StopTimer
#include "include/snd_command.h"

#pragma thumb on

void SND_StopTimer(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags)
{
    int alarmNo;
    u32 mask;

    mask = alarmBitMask;
    alarmNo = 0;

    while (alarmNo < 8 && mask != 0) {
        if (mask & 1) {
            SNDi_IncAlarmId(alarmNo);
        }
        alarmNo++;
        mask >>= 1;
    }
    PushCommand_impl(13, chBitMask, capBitMask, alarmBitMask, flags);
}
