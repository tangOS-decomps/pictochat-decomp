// decomp: module=unk_autoload_0 addr=0x0232310c name=Keyboard_FindKeyAt
#include "include/keyboard.h"

#pragma optimize_for_size on

const KeyRect *Keyboard_FindKeyAt(KeyboardPanel *panel, int x, int y)
{
    const KeyRect *keys = panel->layout->keys;
    int count = panel->layout->count;
    int originY = G_0238ef0c.y;
    int originX = G_0238ef0c.x;
    int i;

    for (i = 0; i < count; i++) {
        const KeyRect *key = &keys[i];

        if (originY + key->y > y)
            continue;
        if (y >= originY + (key->y + key->height))
            continue;
        if (originX + key->x > x)
            continue;
        if (x >= originX + (key->x + key->width))
            continue;
        if (!panel->unk_34 || key->type != 2)
            return key;
    }

    if (panel->unk_34) {
        u32 j;

        for (j = 0; j < 2; j++) {
            const KeyRect *key = &G_0233af1c[j];

            if (originY + key->y > y)
                continue;
            if (y >= originY + (key->y + key->height))
                continue;
            if (originX + key->x > x)
                continue;
            if (x >= originX + (key->x + key->width))
                continue;
            return key;
        }
    }
    return NULL;
}
