// decomp: module=unk_autoload_0 addr=0x02320938 name=Sound_Init
#include "include/sound.h"
#include "include/snd_effect.h"

void Sound_Init(void)
{
    NNS_SndInit();
    SndEffect_Start(G_0236b7e0, SOUND_EFFECT_BUFFER_SIZE, 1);
    NNS_SndArcInitOnMemory(&G_0236b748, G_0233ff64);
    NNS_SndArcPlayerSetup(NULL);
    NNS_SndHandleInit(&G_0236b73c.handle);
}
