// decomp: module=unk_autoload_0 addr=0x02320e14 name=OamBuffer_AddSpriteAt
#include "include/sprite_anim.h"

void OamBuffer_AddSpriteAt(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, x, y, -1, -1, -1);
}
