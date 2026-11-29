// decomp: module=unk_autoload_0 addr=0x023209c4 name=Sound_RestartEffects
#include "include/sound.h"

extern void SndEffect_Stop(void);
extern void SndEffect_Start(void *buffer, u32 size, int);

extern u8 G_0236b7e0[];

void Sound_RestartEffects(void)
{
    SndEffect_Stop();
    SndEffect_Start(G_0236b7e0, 0x1000, 1);
    if (G_0236b73c.state == SOUND_STATE_NONE) {
        G_0236b73c.state = SOUND_STATE_IDLE_WATCH;
    }
}
