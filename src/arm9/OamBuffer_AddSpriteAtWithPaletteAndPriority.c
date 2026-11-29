// decomp: module=unk_autoload_0 addr=0x02320f74 name=OamBuffer_AddSpriteAtWithPaletteAndPriority
#include "include/sprite_anim.h"

void OamBuffer_AddSpriteAtWithPaletteAndPriority(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int palette, int priority)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, x, y, palette, -1, priority);
}
