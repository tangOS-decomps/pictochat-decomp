// decomp: module=arm7 addr=0x022c75f4 name=SND_SetOutputSelector
// flags: -O4,s
#include "include/nitro/snd/snd.h"

#pragma thumb on

#define REG_SOUNDCNT_8  (*(volatile unsigned char *)0x04000501)

void SND_SetOutputSelector(int left, int right, int channel1, int channel3)
{
    int enable = (REG_SOUNDCNT_8 & 0x80) ? 1 : 0;
    REG_SOUNDCNT_8 = (unsigned char)((enable << 7) | (channel3 << 5) | (channel1 << 4) | (right << 2) | left);
}
