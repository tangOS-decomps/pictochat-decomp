// flags: -O4,p
#include "include/snd_command.h"
#include "include/nitro/snd/snd.h"

#pragma push
#pragma thumb on

void SND_AlarmInit(void)
{
    int i;

    for (i = 0; i < SND_ALARM_NUM; i++) {
        G_023c3440[i].func = NULL;
        G_023c3440[i].arg = NULL;
        G_023c3440[i].id = 0;
    }
}
#pragma pop

#pragma push
// Bumping the id makes any notification already in flight for this alarm stale.

#pragma thumb on

void SNDi_IncAlarmId(int alarmNo)
{
    SNDiAlarmCallbackInfo *alarm = &G_023c3440[alarmNo];

    alarm->id++;
}
#pragma pop

u8 SNDi_SetAlarmHandler(int alarmNo, SNDAlarmHandler handler, void *arg)
{
    SNDiAlarmCallbackInfo *alarm = &G_023c3440[alarmNo];

    alarm->func = handler;
    alarm->arg = arg;
    alarm->id++;
    return alarm->id;
}

#pragma push
// The low byte is the alarm number, the next byte the id it was armed with;
// a stale id means the alarm was re-armed or stopped since.

#pragma thumb on

void SNDi_CallAlarmHandler(int alarmNo)
{
    u8 index = (u8)alarmNo;
    u8 id = (u8)(alarmNo >> 8);
    SNDiAlarmCallbackInfo *alarm = &G_023c3440[index];

    if (id != alarm->id) {
        return;
    }
    if (alarm->func == NULL) {
        return;
    }
    alarm->func(alarm->arg);
}
#pragma pop
