// decomp: module=unk_autoload_0 addr=0x023237e4 name=Keyboard_NextPage
#include "include/keyboard.h"
#include "include/owner_info.h"

#pragma optimize_for_size on

extern void Sound_PlaySeq(int sound);

void Keyboard_NextPage(void)
{
    s32 nextPage[2][5] = {
        { KEYBOARD_PAGE_2, KEYBOARD_PAGE_0, KEYBOARD_PAGE_3, KEYBOARD_PAGE_4, KEYBOARD_PAGE_1 },
        { KEYBOARD_PAGE_2, KEYBOARD_PAGE_3, KEYBOARD_PAGE_1, KEYBOARD_PAGE_4, KEYBOARD_PAGE_0 },
    };

    if (OWNER_CONFIG->language == LANGUAGE_JAPANESE)
        Keyboard_LoadPage(nextPage[0][G_0238ef0c.panel.page]);
    else
        Keyboard_LoadPage(nextPage[1][G_0238ef0c.panel.page]);
    Sound_PlaySeq(0x14);
}
