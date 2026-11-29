// decomp: module=unk_autoload_0 addr=0x02337710 name=SND_SetPlayerVolume
#include "include/nitro/snd/snd.h"

#pragma thumb on
void SND_SetPlayerVolume(int a, int b) { SNDi_SetPlayerParam(a, 6, b, 2); }
