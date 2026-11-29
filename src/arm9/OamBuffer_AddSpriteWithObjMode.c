// decomp: module=unk_autoload_0 addr=0x02320e88 name=OamBuffer_AddSpriteWithObjMode
#include "include/sprite_anim.h"

void OamBuffer_AddSpriteWithObjMode(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int objMode)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, 0, 0, -1, objMode, -1);
}
