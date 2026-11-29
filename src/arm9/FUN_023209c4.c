// decomp: module=unk_autoload_0 addr=0x023209c4 name=FUN_023209c4
#include "include/sound.h"

extern void FUN_023301a0(void);
extern void FUN_0233016c(void *buffer, u32 size, int);

extern u8 gSoundHeap[];

void FUN_023209c4(void)
{
    FUN_023301a0();
    FUN_0233016c(gSoundHeap, 0x1000, 1);
    if (gSound.state == SOUND_STATE_NONE) {
        gSound.state = SOUND_STATE_IDLE_WATCH;
    }
}
