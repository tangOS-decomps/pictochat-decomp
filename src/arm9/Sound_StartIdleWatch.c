// decomp: module=unk_autoload_0 addr=0x02320a00 name=Sound_StartIdleWatch
#include "include/sound.h"

void Sound_StartIdleWatch(void)
{
    gSound.state = SOUND_STATE_IDLE_WATCH;
}
