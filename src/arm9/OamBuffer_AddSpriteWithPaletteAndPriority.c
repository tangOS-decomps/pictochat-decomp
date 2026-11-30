#include "include/sprite_anim.h"

void OamBuffer_AddSpriteWithPaletteAndPriority(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int palette, int priority)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, 0, 0, palette, -1, priority);
}
