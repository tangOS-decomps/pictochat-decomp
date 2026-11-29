// decomp: module=unk_autoload_0 addr=0x02320994 name=Sound_IsBusy
#include "include/sound.h"

extern u16 FUN_0232e998(int player);
extern u32 FUN_02337ed0(void);

BOOL Sound_IsBusy(void)
{
    int player = 0;
    int playing = 0;

    for (; player < SOUND_PLAYER_COUNT; player++) {
        playing += FUN_0232e998(player);
    }

    if ((FUN_02337ed0() & 0xFFF5) || playing) {
        return TRUE;
    }
    return FALSE;
}
