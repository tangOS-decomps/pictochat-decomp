// decomp: module=unk_autoload_0 addr=0x023215d0 name=TextCanvas_GetMain
#pragma optimize_for_size on
#include "include/text_canvas.h"
#include "include/name_tag_cache.h"

TextCanvas *TextCanvas_GetMain(void)
{
    G_0236db34.main.isMainScreen = TRUE;
    G_0236db34.main.pixels = G_0236db74;
    return &G_0236db34.main;
}
