// decomp: module=unk_autoload_0 addr=0x02320ed4 name=OamBuffer_AddSpriteAtWithPaletteAndObjMode
#include "include/sprite_anim.h"

void OamBuffer_AddSpriteAtWithPaletteAndObjMode(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int palette, int objMode)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, x, y, palette, objMode, -1);
}
