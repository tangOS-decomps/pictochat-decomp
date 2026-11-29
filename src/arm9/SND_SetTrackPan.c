// decomp: module=unk_autoload_0 addr=0x02337740 name=SND_SetTrackPan
#include "include/nitro/snd/snd.h"

#pragma thumb on
void SND_SetTrackPan(int a, int b, int c) { SNDi_SetTrackParam(a, b, 0x1a, c, 1); }
