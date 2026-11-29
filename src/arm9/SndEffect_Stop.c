// decomp: module=unk_autoload_0 addr=0x023301a0 name=SndEffect_Stop
#include "include/snd_effect.h"

void SndEffect_Stop(void)
{
    if (sSndEffect.type == SND_EFFECT_TYPE_1)
        SND_SetSurroundDecay(0);

    NNS_SndCaptureStopEffect();
}
