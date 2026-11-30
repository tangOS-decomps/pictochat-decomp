// decomp: module=unk_autoload_0 addr=0x023209ec name=Sound_StopEffects
#include "include/sound.h"
#include "include/snd_effect.h"

void Sound_StopEffects(void)
{
    G_0236b73c.state = SOUND_STATE_2;
    SndEffect_Stop();
}
