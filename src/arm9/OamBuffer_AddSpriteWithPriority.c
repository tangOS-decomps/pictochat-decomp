// decomp: module=unk_autoload_0 addr=0x02320f00 name=OamBuffer_AddSpriteWithPriority
#include "include/sprite_anim.h"

void OamBuffer_AddSpriteWithPriority(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int priority)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, 0, 0, -1, -1, priority);
}
