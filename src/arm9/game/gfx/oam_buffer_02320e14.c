// flags: -O4,p
#include "include/sprite_anim.h"
#include "include/oam_buffer.h"

void OamBuffer_AddSpriteAt(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, x, y, -1, -1, -1);
}

void OamBuffer_AddSpriteWithPalette(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int palette)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, 0, 0, palette, -1, -1);
}

void OamBuffer_AddSpriteAtWithPalette(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int palette)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, x, y, palette, -1, -1);
}

void OamBuffer_AddSpriteWithObjMode(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int objMode)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, 0, 0, -1, objMode, -1);
}

void OamBuffer_AddSpriteAtWithObjMode(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int objMode)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, x, y, -1, objMode, -1);
}

void OamBuffer_AddSpriteAtWithPaletteAndObjMode(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int palette, int objMode)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, x, y, palette, objMode, -1);
}

void OamBuffer_AddSpriteWithPriority(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int priority)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, 0, 0, -1, -1, priority);
}

void OamBuffer_AddSpriteAtWithPriority(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int priority)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, x, y, -1, -1, priority);
}

void OamBuffer_AddSpriteWithPaletteAndPriority(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int palette, int priority)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, 0, 0, palette, -1, priority);
}

void OamBuffer_AddSpriteAtWithPaletteAndPriority(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int palette, int priority)
{
    OamBuffer_AddSprite(sprite, anim, buf, frameNo, x, y, palette, -1, priority);
}

#pragma push
#pragma optimize_for_size on

BOOL OamBuffer_AddEntry(OamBuffer *buf, const OamEntry *entry, const OamAffine *affine)
{
    if (buf->entryCount == OAM_ENTRY_COUNT - 1) {
        return FALSE;
    }
    if (affine != NULL && buf->affineCount == OAM_AFFINE_COUNT - 1) {
        return FALSE;
    }

    buf->entries[buf->entryCount] = *entry;
    buf->entries[buf->entryCount].affineIndex = affine != NULL ? buf->affineCount : 0;
    if (affine != NULL) {
        buf->affine[buf->affineCount] = *affine;
        buf->affineCount++;
    }
    buf->entryCount++;
    return TRUE;
}
#pragma pop
