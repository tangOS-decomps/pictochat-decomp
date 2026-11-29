// decomp: module=arm7 addr=0x022c8268 name=SND_SetExChannelSustain
#include "include/nitro/snd/snd.h"

void SND_SetExChannelSustain(int param_1, unsigned char param_2) {
    *(unsigned char *)(param_1 + 0x1d) = param_2;
}

