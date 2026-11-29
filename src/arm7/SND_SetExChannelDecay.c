// decomp: module=arm7 addr=0x022c8254 name=SND_SetExChannelDecay
#include "include/nitro/snd/snd.h"

extern unsigned short SndEx_CalcDecayCoeff(int value);

void SND_SetExChannelDecay(void *object, int value)
{
    *(unsigned short *)((char *)object + 0x1e) = SndEx_CalcDecayCoeff(value);
}
