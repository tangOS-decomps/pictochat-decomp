// decomp: module=arm7 addr=0x022c9ab8 name=SND_AlarmInit
// flags: -O4,s
#include "include/nitro/snd/snd.h"

#pragma thumb on

extern SNDWork G_0380583c;              // SNDi_Work

void SND_AlarmInit(void)
{
    int i;

    for (i = 0; i < SND_ALARM_NUM; i++) {
        G_0380583c.alarm[i].enable = 0;
        G_0380583c.alarm[i].id = 0;
    }
}
