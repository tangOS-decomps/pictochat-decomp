// decomp: module=unk_autoload_0 addr=0x02320e3c name=OamBuffer_AddSpriteWithPalette
#include "include/sprite_anim.h"

void OamBuffer_AddSpriteWithPalette(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int palette)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, 0, 0, palette, -1, -1);
}
