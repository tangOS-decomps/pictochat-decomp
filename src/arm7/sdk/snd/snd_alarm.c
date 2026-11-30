// flags: -O4,s
#include "include/snd_exchannel_arm7.h"

#pragma push
#pragma thumb on

void SND_AlarmInit(void)
{
    int i;

    for (i = 0; i < SND_ALARM_NUM; i++) {
        SNDi_Work.alarm[i].enable = 0;
        SNDi_Work.alarm[i].id = 0;
    }
}
#pragma pop
