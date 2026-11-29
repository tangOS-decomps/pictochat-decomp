// decomp: module=unk_autoload_0 addr=0x02330248 name=SndEffect_OnCapture
#include "include/snd_effect.h"

void DC_FlushRange(void *start, u32 size);

// Capture callback: run the hooks and the effect over the block, then write
// it back so the ARM7 plays the processed sound.
void SndEffect_OnCapture(void *bufL, void *bufR, u32 len, int format, void *arg)
{
    SndEffect *effect = (SndEffect *)arg;

    if (effect->preHook != NULL)
        effect->preHook(bufL, bufR, len, format, effect->preHookArg);
    effect->process(bufL, bufR, len, effect);
    if (effect->postHook != NULL)
        effect->postHook(bufL, bufR, len, format, effect->postHookArg);

    DC_FlushRange(bufL, len);
    DC_FlushRange(bufR, len);
}
