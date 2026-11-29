// decomp: module=unk_autoload_0 addr=0x02320e60 name=OamBuffer_AddSpriteAtWithPalette
#include "include/sprite_anim.h"

void OamBuffer_AddSpriteAtWithPalette(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int palette)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, x, y, palette, -1, -1);
}
