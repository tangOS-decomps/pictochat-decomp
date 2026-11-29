// decomp: module=unk_autoload_0 addr=0x02337720 name=SND_SetPlayerChannelPriority
#include "include/nitro/snd/snd.h"

#pragma thumb on
void SND_SetPlayerChannelPriority(int a, int b) { SNDi_SetPlayerParam(a, 4, b, 1); }
