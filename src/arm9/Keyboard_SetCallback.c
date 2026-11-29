// decomp: module=unk_autoload_0 addr=0x02323458 name=Keyboard_SetCallback
#include "include/keyboard.h"

#pragma optimize_for_size on

void Keyboard_SetCallback(KeyboardCallback callback, void *arg)
{
    G_0238ef0c.panel.callback = callback;
    G_0238ef0c.panel.callbackArg = arg;
}
