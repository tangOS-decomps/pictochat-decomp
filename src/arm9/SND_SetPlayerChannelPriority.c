#include "include/nitro/snd/snd.h"

#pragma thumb on
void SND_SetPlayerChannelPriority(int a, int b) { SNDi_SetPlayerParam(a, 4, b, 1); }
