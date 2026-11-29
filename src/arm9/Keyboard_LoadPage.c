// decomp: module=unk_autoload_0 addr=0x023236cc name=Keyboard_LoadPage
#include "include/keyboard.h"

#pragma optimize_for_size on

void Keyboard_LoadPage(s32 page)
{
    Keyboard *keyboard = &G_0238ef0c;

    keyboard->panel.page = page;
    keyboard->panel.unk_0 = 0;
    keyboard->panel.unk_4 = 0;
    keyboard->panel.action = 0;
    keyboard->panel.unk_22 = 0;
    keyboard->panel.unk_26 = 0;
    keyboard->panel.unk_24 = 0;
    RepeatTimer_Init(&G_0238ef0c.panel.repeat, 40, 5);

    /* keyChars skips the count word at the start of each table. */
    switch (page) {
    case KEYBOARD_PAGE_0:
        G_0238ef0c.panel.layout = &G_0233af2c[0];
        G_0238ef0c.panel.keyChars = (const u16 *)&G_0233fc8c + 1;
        break;
    case KEYBOARD_PAGE_1:
        G_0238ef0c.panel.layout = &G_0233af2c[1];
        G_0238ef0c.panel.keyChars = (const u16 *)&G_0233fdb4 + 1;
        G_0238ef0c.panel.unk_26 = 4;
        break;
    case KEYBOARD_PAGE_2:
        G_0238ef0c.panel.layout = &G_0233af2c[2];
        G_0238ef0c.panel.keyChars = (const u16 *)&G_0233fd44 + 1;
        break;
    case KEYBOARD_PAGE_3:
        G_0238ef0c.panel.layout = &G_0233af2c[3];
        G_0238ef0c.panel.keyChars = (const u16 *)&G_0233fef4 + 1;
        break;
    case KEYBOARD_PAGE_4:
        G_0238ef0c.panel.layout = &G_0233af2c[4];
        G_0238ef0c.panel.keyChars = (const u16 *)&G_0233fe84 + 1;
        break;
    }
    FUN_023231f4(&G_0238ef0c.panel);
    FUN_023232e8(&G_0238ef0c.panel);
    FUN_023240f4(&G_0238ef0c.panel);
}
