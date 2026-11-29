// decomp: module=unk_autoload_0 addr=0x02320c84 name=OamBuffer_AddSprite
#pragma optimize_for_size on
#include "include/sprite_anim.h"

extern SpriteFrameSize *SpriteData_GetFrame(void *sprite, u32 frame);
extern int Font_GetStartX(SpriteAnchor anchor, int width);
extern int Font_GetStartY(SpriteAnchor anchor, int height);
extern u16 SpriteData_GetCellCount(void *sprite, u32 frame);
extern SpriteCell *SpriteData_GetCells(void *sprite, u32 frame);

BOOL OamBuffer_AddSprite(void *sprite, SpriteAnim *anim, OamBuffer *buf, int frameNo, int x, int y,
                  int palette, int objMode, int priority)
{
    SpriteAnimFrame *animFrame;
    SpriteFrameSize *size;
    u32 frame;
    u32 charBase;
    int cellCount;
    SpriteCell *cell;
    int i;
    OamEntry *entry;

    animFrame = &anim->frames[frameNo];
    size = SpriteData_GetFrame(sprite, animFrame->frame);
    x += Font_GetStartX(animFrame->x, size->width);
    y += Font_GetStartY(animFrame->y, size->height);

    frame = animFrame->frame;
    cellCount = SpriteData_GetCellCount(sprite, frame);
    cell = SpriteData_GetCells(sprite, frame);
    SpriteData_GetFrame(sprite, frame);

    charBase = 0;
    for (i = 0; i < buf->charLoadCount; i++) {
        if (buf->charLoads[i].charData == sprite) {
            charBase = buf->charLoads[i].vramOffset >> 7;
        }
    }

    for (i = 0; i < cellCount; i++, cell++) {
        entry = &buf->entries[buf->entryCount];
        *entry = cell->oam;
        if ((int)entry->y + y >= 192) {
            continue;
        }
        entry->attr2 = (entry->attr2 & ~0x3FF) | (cell->charNo + charBase);
        entry->x += x;
        entry->y += y;
        if (palette >= 0) {
            entry->palette = palette;
        }
        if (objMode >= 0) {
            entry->objMode = objMode;
        }
        if (priority >= 0) {
            entry->priority = priority;
        }
        buf->entryCount++;
    }
    return TRUE;
}
