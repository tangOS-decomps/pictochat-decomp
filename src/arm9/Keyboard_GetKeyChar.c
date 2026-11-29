// decomp: module=unk_autoload_0 addr=0x02323c90 name=Keyboard_GetKeyChar
#include "include/keyboard.h"

#pragma optimize_for_size on

#define CHAR_BACKSPACE 8
#define CHAR_NEWLINE 10
#define CHAR_SPACE 0x20
#define CHAR_WIDE_SPACE 0x3000

u16 Keyboard_GetKeyChar(KeyboardPanel *panel, u16 key)
{
    u16 numSpecial;
    u16 ch;

    if (key == 0)
        return 0;

    numSpecial = panel->layout->unk_c;
    if (key <= numSpecial) {
        switch (key) {
        case 1:
            return CHAR_BACKSPACE;
        case 2:
            return CHAR_NEWLINE;
        case 3:
            if (panel->page == KEYBOARD_PAGE_1)
                return CHAR_WIDE_SPACE;
            return CHAR_SPACE;
        case 6:
            if (panel->page == KEYBOARD_PAGE_1)
                return 7;
            break;
        case 7:
            if (panel->page == KEYBOARD_PAGE_1)
                return 9;
            break;
        case 8:
            if (panel->page == KEYBOARD_PAGE_1)
                return 11;
            break;
        default:
            return 0;
        }
    } else {
        ch = panel->keyChars[key - numSpecial - 1];
        if (ch <= CHAR_SPACE)
            return 0;
        return ch;
    }
    return 0;
}
