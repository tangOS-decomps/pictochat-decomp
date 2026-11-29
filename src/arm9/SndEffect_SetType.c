// decomp: module=unk_autoload_0 addr=0x023301bc name=SndEffect_SetType
#include "include/snd_effect.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/interrupt.h"

void SndEffect_ProcessNone(void *bufL, void *bufR, u32 len, SndEffect *effect);
void SndEffect_ProcessSurround(void *bufL, void *bufR, u32 len, SndEffect *effect);

#define SURROUND_DECAY 0x3000

void SndEffect_SetType(int type)
{
    u32 enabled;

    if (type == sSndEffect.type)
        return;

    if (sSndEffect.type == SND_EFFECT_TYPE_1)
        SND_SetSurroundDecay(0);

    enabled = OS_DisableInterrupts();
    MIi_CpuClear16(0, sSndEffect.work, sizeof(sSndEffect.work));
    sSndEffect.type = type;

    switch (type) {
    case SND_EFFECT_TYPE_1:
        sSndEffect.process = SndEffect_ProcessSurround;
        break;
    case SND_EFFECT_TYPE_2:
        sSndEffect.process = FUN_023303cc;
        break;
    case SND_EFFECT_TYPE_3:
        sSndEffect.process = FUN_02330518;
        break;
    case SND_EFFECT_NONE:
        sSndEffect.process = SndEffect_ProcessNone;
        break;
    default:
        sSndEffect.process = SndEffect_ProcessNone;
        break;
    }

    OS_RestoreInterrupts(enabled);

    if (type == SND_EFFECT_TYPE_1)
        SND_SetSurroundDecay(SURROUND_DECAY);
}
