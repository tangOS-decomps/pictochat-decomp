#include "include/sprite_anim.h"

void OamBuffer_AddSpriteWithPriority(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int priority)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, 0, 0, -1, -1, priority);
}
