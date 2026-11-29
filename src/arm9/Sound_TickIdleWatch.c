// decomp: module=unk_autoload_0 addr=0x02320a20 name=Sound_TickIdleWatch
#include "include/sound.h"

#define SOUND_IDLE_GRACE_FRAMES 30
#define SOUND_IDLE_RESET_FRAMES 40

extern BOOL Sound_IsBusy(void);
extern void FUN_023209c4(void);

void Sound_TickIdleWatch(void)
{
    if (gSound.idleFrames < SOUND_IDLE_GRACE_FRAMES) {
        gSound.idleFrames++;
    }
    if (gSound.idleFrames >= SOUND_IDLE_GRACE_FRAMES) {
        if (!Sound_IsBusy()) {
            if (++gSound.idleFrames >= SOUND_IDLE_RESET_FRAMES) {
                FUN_023209c4();
                gSound.idleFrames = 0;
            }
        } else {
            gSound.idleFrames = SOUND_IDLE_GRACE_FRAMES;
        }
    }
}
