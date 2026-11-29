// decomp: module=unk_autoload_0 addr=0x02337730 name=SND_SetTrackPitch
#include "include/nitro/snd/snd.h"

#pragma thumb on
void SND_SetTrackPitch(int a, int b, int c) { SNDi_SetTrackParam(a, b, 0xc, c, 2); }
