// decomp: module=unk_autoload_0 addr=0x023215e4 name=TextCanvas_GetSub
#pragma optimize_for_size on
#include "include/text_canvas.h"
#include "include/name_tag_cache.h"

TextCanvas *TextCanvas_GetSub(void)
{
    G_0236db34.sub.isMainScreen = FALSE;
    G_0236db34.sub.pixels = G_0237db74;
    return &G_0236db34.sub;
}
