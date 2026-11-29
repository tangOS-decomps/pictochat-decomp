// decomp: module=unk_autoload_0 addr=0x02322cb8 name=Fade_IsDone
#include "include/screen_fade.h"

#pragma optimize_for_size on

BOOL Fade_IsDone(void)
{
    if (G_0233ae40.mode == FADE_NONE)
        return TRUE;
    return FALSE;
}
