// decomp: module=unk_autoload_0 addr=0x02337e38 name=SND_AlarmInit
#include "include/snd_command.h"
#include "include/nitro/snd/snd.h"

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

