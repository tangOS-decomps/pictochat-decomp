// decomp: module=unk_autoload_0 addr=0x02322c4c name=Fade_Update
#include "include/screen_fade.h"

#pragma optimize_for_size on

void Fade_Update(void)
{
    int brightness = 0;
    s32 mode = G_0233ae40.mode;

    if (mode == FADE_NONE)
        return;

    G_0238ede0.fadeTimer++;
    if (mode == FADE_FROM_WHITE)
        brightness = ((G_0233ae40.duration - G_0238ede0.fadeTimer) << 4) / G_0233ae40.duration;
    else if (mode == FADE_TO_WHITE)
        brightness = (G_0238ede0.fadeTimer << 4) / G_0233ae40.duration;

    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT_SUB, brightness);

    if (G_0238ede0.fadeTimer == G_0233ae40.duration)
        G_0233ae40.mode = FADE_NONE;
}
