// decomp: module=unk_autoload_0 addr=0x02322c34 name=Fade_StartToWhite
#include "include/screen_fade.h"

#pragma optimize_for_size on

void Fade_StartToWhite(void)
{
    G_0233ae40.mode = FADE_TO_WHITE;
    G_0238ede0.fadeTimer = 0;
}
