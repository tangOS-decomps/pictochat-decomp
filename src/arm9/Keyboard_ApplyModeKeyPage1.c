// decomp: module=unk_autoload_0 addr=0x023242c0 name=Keyboard_ApplyModeKeyPage1
#pragma optimize_for_size on
#include "include/keyboard.h"

extern const KeyCharTable G_0233fe1c;

void Keyboard_ApplyModeKeyPage1(KeyboardPanel *panel)
{
    if (panel->action >= 4 && panel->action <= 5) {
        switch (panel->action) {
        case 4:
            panel->keyChars = (const u16 *)&G_0233fdb4 + 1;
            panel->unk_26 = 4;
            break;
        case 5:
            panel->keyChars = (const u16 *)&G_0233fe1c + 1;
            panel->unk_26 = 5;
            break;
        }
        FUN_023231f4(panel);
    }
}
