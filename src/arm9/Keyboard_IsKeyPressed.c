// decomp: module=unk_autoload_0 addr=0x02323d14 name=Keyboard_IsKeyPressed
#include "include/keyboard.h"

#pragma optimize_for_size on

BOOL Keyboard_IsKeyPressed(void)
{
    return G_0238ef0c.panel.unk_0 != 0;
}
