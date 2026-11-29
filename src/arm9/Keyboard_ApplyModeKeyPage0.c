// decomp: module=unk_autoload_0 addr=0x023242fc name=Keyboard_ApplyModeKeyPage0
#pragma optimize_for_size on
#include "include/keyboard.h"

/* The three character sets of the first page: plain, after mode key 4, after mode key 5. */
typedef struct {
    const KeyCharTable *sets[3];
} KeyCharSets;

extern const KeyCharSets G_0233a044;

void Keyboard_ApplyModeKeyPage0(KeyboardPanel *panel)
{
    KeyCharSets charSets = G_0233a044;

    switch (panel->unk_26) {
    case 0:
        if (panel->action == 4) {
            panel->unk_26 = 4;
        } else if (panel->action == 5) {
            panel->unk_26 = 5;
        }
        break;
    case 4:
        if (panel->action == 4) {
            panel->unk_26 = 0;
        } else if (panel->action == 5) {
            panel->unk_26 = 5;
        } else {
            panel->unk_26 = 0;
        }
        break;
    case 5:
        if (panel->action == 4) {
            panel->unk_26 = 4;
        } else if (panel->action == 5) {
            panel->unk_26 = 0;
        }
        break;
    }

    switch (panel->unk_26) {
    case 0:
        panel->keyChars = charSets.sets[0]->chars;
        break;
    case 4:
        panel->keyChars = charSets.sets[1]->chars;
        break;
    case 5:
        panel->keyChars = charSets.sets[2]->chars;
        break;
    }
    FUN_023231f4(panel);
}
