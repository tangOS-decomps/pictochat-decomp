// decomp: module=unk_autoload_0 addr=0x02320a20 name=Sound_TickIdleWatch
#include "include/sound.h"

#define SOUND_IDLE_GRACE_FRAMES 30
#define SOUND_IDLE_RESET_FRAMES 40

extern BOOL Sound_IsBusy(void);
extern void Sound_RestartEffects(void);

void Sound_TickIdleWatch(void)
{
    if (G_0236b73c.idleFrames < SOUND_IDLE_GRACE_FRAMES) {
        G_0236b73c.idleFrames++;
    }
    if (G_0236b73c.idleFrames >= SOUND_IDLE_GRACE_FRAMES) {
        if (!Sound_IsBusy()) {
            if (++G_0236b73c.idleFrames >= SOUND_IDLE_RESET_FRAMES) {
                Sound_RestartEffects();
                G_0236b73c.idleFrames = 0;
            }
        } else {
            G_0236b73c.idleFrames = SOUND_IDLE_GRACE_FRAMES;
        }
    }
}
