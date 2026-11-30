// decomp: module=arm7 addr=0x022c7564 name=SND_Enable
// flags: -O4,s
#include "include/nitro/snd/snd.h"

#pragma thumb on

#define REG_SOUNDCNT_8 (*(volatile unsigned char *)0x04000501)

void SND_Enable(void)
{
    REG_SOUNDCNT_8 |= 0x80;
}
