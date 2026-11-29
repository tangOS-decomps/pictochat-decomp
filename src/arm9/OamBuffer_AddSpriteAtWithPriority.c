// decomp: module=unk_autoload_0 addr=0x02320f24 name=OamBuffer_AddSpriteAtWithPriority
#include "include/sprite_anim.h"

void OamBuffer_AddSpriteAtWithPriority(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int priority)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, x, y, -1, -1, priority);
}
