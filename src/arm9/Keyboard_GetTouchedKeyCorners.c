// decomp: module=unk_autoload_0 addr=0x02323d44 name=Keyboard_GetTouchedKeyCorners
#include "include/keyboard.h"

#pragma optimize_for_size on

/* Writes the four corners of the touched key as (x, y) pairs:
   top left, top right, bottom left, bottom right. */
void Keyboard_GetTouchedKeyCorners(s16 *corners)
{
    Keyboard *keyboard = &G_0238ef0c;

    corners[0] = keyboard->x + keyboard->panel.touchedKey->x;
    corners[1] = keyboard->y + keyboard->panel.touchedKey->y;
    corners[2] = keyboard->x + (keyboard->panel.touchedKey->x + keyboard->panel.touchedKey->width);
    corners[3] = keyboard->y + keyboard->panel.touchedKey->y;
    corners[4] = keyboard->x + keyboard->panel.touchedKey->x;
    corners[5] = keyboard->y + (keyboard->panel.touchedKey->y + keyboard->panel.touchedKey->height);
    corners[6] = keyboard->x + (keyboard->panel.touchedKey->x + keyboard->panel.touchedKey->width);
    corners[7] = keyboard->y + (keyboard->panel.touchedKey->y + keyboard->panel.touchedKey->height);
}
