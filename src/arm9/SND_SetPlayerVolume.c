#include "include/nitro/snd/snd.h"

#pragma thumb on
void SND_SetPlayerVolume(int a, int b) { SNDi_SetPlayerParam(a, 6, b, 2); }
