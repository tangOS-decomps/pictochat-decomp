// decomp: module=unk_autoload_0 addr=0x02320a0c name=Sound_Update
#include "include/sound.h"

extern void Sound_TickIdleWatch(void);

void Sound_Update(void)
{
    if (G_0236b73c.state == SOUND_STATE_IDLE_WATCH) {
        Sound_TickIdleWatch();
    }
}
