// decomp: module=unk_autoload_0 addr=0x023209ec name=FUN_023209ec
#include "include/sound.h"

extern void SndEffect_Stop(void);

void FUN_023209ec(void)
{
    G_0236b73c.state = SOUND_STATE_2;
    SndEffect_Stop();
}
