// decomp: module=unk_autoload_0 addr=0x02323834 name=Keyboard_GetPage
#include "include/keyboard.h"
#include "include/draw_canvas.h"

#pragma optimize_for_size on

s32 Keyboard_GetPage(void)
{
    return G_0238ef0c.panel.page;
}
