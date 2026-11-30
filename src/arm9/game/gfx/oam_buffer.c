// flags: -O4,p
#include "include/oam_buffer.h"
#include "include/nitro/gx/gx_load.h"
#include "include/sprite_data.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/os/interrupt.h"

#pragma push
#pragma optimize_for_size on

void OamBuffer_Reset(OamBuffer *buf)
{
    int i;

    for (i = 0; i < OAM_MAX_CHAR_LOADS; i++) {
        buf->charLoads[i].charData = 0;
        buf->charLoads[i].vramOffset = 0;
    }
    buf->charLoadCount = 0;
    buf->charVramOffset = 0;
    buf->entryCount = 0;
    buf->affineCount = 0;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void OamBuffer_LoadCharacters(OamBuffer *buf, void *charData)
{
    buf->charLoads[buf->charLoadCount].charData = charData;
    buf->charLoads[buf->charLoadCount].vramOffset = buf->charVramOffset;

    if (buf == &G_0236c8a8.main) {
        GX_LoadOBJ(CharData_GetPixels(charData), buf->charVramOffset, CharData_GetSize(charData));
    } else {
        GXS_LoadOBJ(CharData_GetPixels(charData), buf->charVramOffset, CharData_GetSize(charData));
    }

    buf->charVramOffset += CharData_GetSize(charData);
    buf->charLoadCount++;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Oam_ClearAll(void)
{
    G_0236c8a8.sub.entryCount = 0;
    G_0236c8a8.main.entryCount = 0;
    G_0236c8a8.sub.affineCount = 0;
    G_0236c8a8.main.affineCount = 0;
    G_0236c8a8.transferPending = FALSE;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

extern void OamBuffer_PackAffine(OamEntry *dest, const OamAffine *src);

#define OAM_HIDDEN_FILL 0xC0

void Oam_FinishFrame(void)
{
    int i;

    MIi_CpuClearFast(OAM_HIDDEN_FILL, &G_0236c8a8.main.entries[G_0236c8a8.main.entryCount],
                 (OAM_ENTRY_COUNT - G_0236c8a8.main.entryCount) * sizeof(OamEntry));
    MIi_CpuClearFast(OAM_HIDDEN_FILL, &G_0236c8a8.sub.entries[G_0236c8a8.sub.entryCount],
                 (OAM_ENTRY_COUNT - G_0236c8a8.sub.entryCount) * sizeof(OamEntry));

    for (i = 0; i < OAM_AFFINE_COUNT; i++) {
        OamBuffer_PackAffine(&G_0236c8a8.main.entries[i * 4], &G_0236c8a8.main.affine[i]);
        OamBuffer_PackAffine(&G_0236c8a8.sub.entries[i * 4], &G_0236c8a8.sub.affine[i]);
    }

    DC_StoreRange(G_0236c8a8.main.entries, sizeof(G_0236c8a8.main.entries));
    DC_StoreRange(G_0236c8a8.sub.entries, sizeof(G_0236c8a8.sub.entries));
    G_0236c8a8.transferPending = TRUE;
    OS_WaitVBlankIntr();
}
#pragma pop

#pragma push
#pragma optimize_for_size on

/* fx32 -> the 8.8 fixed point the OAM affine slots hold. */
void OamBuffer_PackAffine(OamEntry *dest, const OamAffine *src)
{
    dest[0].affineParam = src->a >> 4;
    dest[1].affineParam = src->b >> 4;
    dest[2].affineParam = src->c >> 4;
    dest[3].affineParam = src->d >> 4;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Oam_TransferPending(void)
{
    if (G_0236c8a8.transferPending) {
        GX_LoadOAM(G_0236c8a8.main.entries, 0, sizeof(G_0236c8a8.main.entries));
        GXS_LoadOAM(G_0236c8a8.sub.entries, 0, sizeof(G_0236c8a8.sub.entries));
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

OamBuffer *Oam_GetMainBuffer(void)
{
    return &G_0236c8a8.main;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

OamBuffer *Oam_GetSubBuffer(void)
{
    return &G_0236c8a8.sub;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

BOOL OamBuffer_AddSprite(void *sprite, SpriteAnim *anim, OamBuffer *buf, int frameNo, int x, int y,
                  int palette, int objMode, int priority)
{
    SpriteAnimFrame *animFrame;
    SpriteFrame *size;
    u32 frame;
    u32 charBase;
    int cellCount;
    SpriteCell *cell;
    int i;
    OamEntry *entry;

    animFrame = &anim->frames[frameNo];
    size = SpriteData_GetFrame(sprite, animFrame->frame);
    x += Font_GetStartX(animFrame->x, size->size.width);
    y += Font_GetStartY(animFrame->y, size->size.height);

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
#pragma pop
