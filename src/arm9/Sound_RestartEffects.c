// decomp: module=unk_autoload_0 addr=0x023209c4 name=Sound_RestartEffects
#include "include/sound.h"
#include "include/snd_effect.h"

extern u8 G_0236b7e0[];

void Sound_RestartEffects(void)
{
    SndEffect_Stop();
    SndEffect_Start(G_0236b7e0, 0x1000, 1);
    if (G_0236b73c.state == SOUND_STATE_NONE) {
        G_0236b73c.state = SOUND_STATE_IDLE_WATCH;
    }
}
