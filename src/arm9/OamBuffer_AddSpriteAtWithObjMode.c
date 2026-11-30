#include "include/sprite_anim.h"

void OamBuffer_AddSpriteAtWithObjMode(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int objMode)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, x, y, -1, objMode, -1);
}
