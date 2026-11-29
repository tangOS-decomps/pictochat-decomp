// decomp: module=arm7 addr=0x022c9ab8 name=SND_AlarmInit
// flags: -O4,s
#include "include/nitro/snd/snd.h"

#pragma thumb on

typedef struct SNDAlarm {
    unsigned char enable;               /* +0x00 */
    unsigned char id;                   /* +0x01 */
    unsigned char unk02[0x3e];
} SNDAlarm;

typedef struct SNDiWorkAlarms {
    unsigned char unk000[0xf80];
    SNDAlarm alarm[8];                  /* +0xf80 */
} SNDiWorkAlarms;

extern SNDiWorkAlarms G_0380583c;

void SND_AlarmInit(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        G_0380583c.alarm[i].enable = 0;
        G_0380583c.alarm[i].id = 0;
    }
}
