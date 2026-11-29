// decomp: module=unk_autoload_0 addr=0x023377f4 name=SND_SetupAlarm
#include "include/snd_command.h"

#pragma thumb on

void SND_SetupAlarm(int alarmNo, u32 tick, u32 period, SNDAlarmHandler handler, void *arg)
{
    PushCommand_impl(0x12, alarmNo, tick, period, SNDi_SetAlarmHandler(alarmNo, handler, arg));
}
