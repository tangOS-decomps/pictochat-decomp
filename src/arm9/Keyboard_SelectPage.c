// decomp: module=unk_autoload_0 addr=0x02323798 name=Keyboard_SelectPage
#include "include/keyboard.h"
#include "include/owner_info.h"

#pragma optimize_for_size on

extern void Sound_PlaySeq(int sound);

void Keyboard_SelectPage(int index)
{
    s32 pages[5] = { KEYBOARD_PAGE_0, KEYBOARD_PAGE_2, KEYBOARD_PAGE_1, KEYBOARD_PAGE_3, KEYBOARD_PAGE_4 };

    if (OWNER_CONFIG->language == LANGUAGE_JAPANESE) {
        pages[0] = KEYBOARD_PAGE_1;
        pages[1] = KEYBOARD_PAGE_0;
        pages[2] = KEYBOARD_PAGE_2;
    }
    Keyboard_LoadPage(pages[index]);
    Sound_PlaySeq(0x14);
}
