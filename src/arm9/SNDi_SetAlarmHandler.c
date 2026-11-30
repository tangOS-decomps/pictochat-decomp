// decomp: module=unk_autoload_0 addr=0x02337e68 name=SNDi_SetAlarmHandler

#include "include/snd_command.h"
#include "include/nitro/snd/snd.h"

u8 SNDi_SetAlarmHandler(int alarmNo, SNDAlarmHandler handler, void *arg)
{
    SNDiAlarmCallbackInfo *alarm = &G_023c3440[alarmNo];

    alarm->func = handler;
    alarm->arg = arg;
    alarm->id++;
    return alarm->id;
}
