// decomp: module=unk_autoload_0 addr=0x02322c20 name=Fade_StartFromWhite
#include "include/screen_fade.h"

#pragma optimize_for_size on

void Fade_StartFromWhite(void)
{
    G_0233ae40.mode = FADE_FROM_WHITE;
    G_0238ede0.fadeTimer = 0;
}
