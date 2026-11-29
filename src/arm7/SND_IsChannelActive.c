// decomp: module=arm7 addr=0x022c7888 name=SND_IsChannelActive
// flags: -O4,s

#pragma thumb on

#include "include/snd_channel_arm7.h"
#include "include/nitro/snd/snd.h"

int SND_IsChannelActive(int chNo)
{
    return (REG_SOUNDxCNT_E(chNo) & 0x80) ? 1 : 0;
}
