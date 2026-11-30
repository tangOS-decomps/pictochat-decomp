#include "include/sound.h"
#include "include/snd_effect.h"

void Sound_RestartEffects(void)
{
    SndEffect_Stop();
    SndEffect_Start(G_0236b7e0, SOUND_EFFECT_BUFFER_SIZE, 1);
    if (G_0236b73c.state == SOUND_STATE_NONE) {
        G_0236b73c.state = SOUND_STATE_IDLE_WATCH;
    }
}
