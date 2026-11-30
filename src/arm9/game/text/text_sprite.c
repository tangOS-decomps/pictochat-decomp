// flags: -O4,p
#include "include/text_canvas.h"
#include "include/name_tag_cache.h"
#include "include/string_table.h"
#include "include/owner_info.h"
#include "include/nitro/mi/memory.h"
#include "include/text_sprite.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/os/cache.h"
#include "include/oam_buffer.h"
#include "include/game_common.h"
#include "include/message_table.h"
#include "include/font_access.h"

#pragma push
#pragma optimize_for_size on

TextCanvas *TextCanvas_GetMain(void)
{
    G_0236db34.main.isMainScreen = TRUE;
    G_0236db34.main.pixels = G_0236db74;
    return &G_0236db34.main;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

TextCanvas *TextCanvas_GetSub(void)
{
    G_0236db34.sub.isMainScreen = FALSE;
    G_0236db34.sub.pixels = G_0237db74;
    return &G_0236db34.sub;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void TextCanvas_Init(TextCanvas *canvas, u32 charVramOffset)
{
    u16 charBase;

    NNS_FndInitList(&canvas->sprites, 0);
    StringTable_SetLanguage(USER_INFO_FLAGS->language);
    charBase = charVramOffset >> 7;
    canvas->charBase = charBase;
    canvas->charBase2 = charBase;
    MIi_CpuClearFast(0, canvas->pixels, TEXT_CANVAS_BUFFER_SIZE);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void TextSprite_CreateFromString(TextCanvas *canvas, TextSprite *sprite, void *messages, int stringId)
{
    TextSprite_Init(canvas, sprite, messages, StringTable_GetMessageId(stringId), stringId, NULL, TRUE, TEXT_COLOR_DEFAULT);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void TextSprite_Create(TextCanvas *canvas, TextSprite *sprite, void *messages, int id)
{
    TextSprite_Init(canvas, sprite, messages, id, STRING_ID_NONE, NULL, TRUE, TEXT_COLOR_DEFAULT);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void TextSprite_SetString(TextSprite *sprite, void *messages, int stringId)
{
    TextSprite_Init(sprite->canvas, sprite, messages, (u16)StringTable_GetMessageId(stringId), stringId, NULL, FALSE, TEXT_COLOR_DEFAULT);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void TextSprite_SetMessage(TextSprite *sprite, void *messages, int id)
{
    TextSprite_Init(sprite->canvas, sprite, messages, id, STRING_ID_NONE, NULL, FALSE, TEXT_COLOR_DEFAULT);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void TextSprite_SetText(TextSprite *sprite, const u16 *string)
{
    TextSprite_Init(sprite->canvas, sprite, sprite->messages, sprite->messageId, STRING_ID_NONE, string, FALSE, TEXT_COLOR_DEFAULT);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void TextSprite_LoadCharacters(TextSprite *sprite)
{
    u32 srcOffset = (sprite->charNo - sprite->canvas->charBase) << 7;
    u32 destOffset = sprite->charNo << 7;
    int width;
    int height;
    int size;

    Oam_GetObjDimensions(sprite->objSize, &width, &height);
    size = width * height * sprite->cellsX * sprite->cellsY / 2;
    DC_StoreRange((sprite->canvas->pixels + srcOffset), size);
    if (sprite->canvas->isMainScreen) {
        GX_LoadOBJ(sprite->canvas->pixels + srcOffset, destOffset, size);
    } else {
        GXS_LoadOBJ(sprite->canvas->pixels + srcOffset, destOffset, size);
    }
    sprite->loaded = TRUE;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void TextCanvas_LoadPendingSprites(TextCanvas *canvas)
{
    TextSprite *sprite = NULL;

    while ((sprite = NNS_FndGetNextListObject(&canvas->sprites, sprite)) != NULL) {
        if (!sprite->loaded) {
            TextSprite_LoadCharacters(sprite);
        }
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

/* OBJ shape (attribute 0 bits 14-15) combined with OBJ size (attribute 1 bits 14-15, here at bits 30-31). */
#define OBJ_SHAPE_SQUARE 0x0000
#define OBJ_SHAPE_WIDE   0x4000
#define OBJ_SHAPE_TALL   0x8000
#define OBJ_SIZE(n)      ((n) << 30)

void Oam_GetObjDimensions(s32 objSize, int *width, int *height)
{
    int w;
    int h;

    switch (objSize) {
    case OBJ_SHAPE_SQUARE | OBJ_SIZE(0): w = 8;  h = w; break;
    case OBJ_SHAPE_SQUARE | OBJ_SIZE(1): w = 16; h = w; break;
    case OBJ_SHAPE_SQUARE | OBJ_SIZE(2): w = 32; h = w; break;
    case OBJ_SHAPE_SQUARE | OBJ_SIZE(3): w = 64; h = w; break;
    case OBJ_SHAPE_WIDE | OBJ_SIZE(0):   w = 16; h = 8;  break;
    case OBJ_SHAPE_WIDE | OBJ_SIZE(1):   w = 32; h = 8;  break;
    case OBJ_SHAPE_WIDE | OBJ_SIZE(2):   w = 32; h = 16; break;
    case OBJ_SHAPE_WIDE | OBJ_SIZE(3):   w = 64; h = 32; break;
    case OBJ_SHAPE_TALL | OBJ_SIZE(0):   w = 8;  h = 16; break;
    case OBJ_SHAPE_TALL | OBJ_SIZE(1):   w = 8;  h = 32; break;
    case OBJ_SHAPE_TALL | OBJ_SIZE(2):   w = 16; h = 32; break;
    case OBJ_SHAPE_TALL | OBJ_SIZE(3):   w = 32; h = 64; break;
    }
    *width = w;
    *height = h;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define OBJ_SIZE(n)      ((u32)(n) << 30)

u32 Oam_GetObjSizeForArea(int width, int height)
{
    int tilesX = (width - 1) / 8 + 1;
    int tilesY = (height - 1) / 8 + 1;

    if (tilesX <= 2) {
        if (tilesY <= 2) {
            return OBJ_SHAPE_SQUARE | OBJ_SIZE(1);
        }
        return OBJ_SHAPE_SQUARE | OBJ_SIZE(2);
    }
    if (tilesX <= 4) {
        if (tilesY <= 2) {
            return OBJ_SHAPE_WIDE | OBJ_SIZE(2);
        }
        if (tilesY <= 4) {
            return OBJ_SHAPE_SQUARE | OBJ_SIZE(2);
        }
        return OBJ_SHAPE_SQUARE | OBJ_SIZE(3);
    }
    if (tilesY <= 2) {
        return OBJ_SHAPE_WIDE | OBJ_SIZE(2);
    }
    if (tilesY <= 4) {
        return OBJ_SHAPE_WIDE | OBJ_SIZE(3);
    }
    return OBJ_SHAPE_SQUARE | OBJ_SIZE(3);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

// Size of string as message id would draw it, and the top-left corner its anchors give.
void MessageTable_MeasureText(MessageTable *messages, int id, int *x, int *y, int *width, int *height, const u16 *string)
{
    MessageEntry *entry = MessageTable_GetEntry(messages, id);

    *width = Font_GetTextWidth(&Font_GetTable()[entry->font], string, entry->spacingX);
    *height = Font_GetTextHeight(&Font_GetTable()[entry->font], string, entry->spacingY);
    *x = Font_GetStartX(entry->x, *width);
    *y = Font_GetStartY(entry->y, *height);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

int TextCanvas_DrawMessage(TextCanvas *canvas, void *messages, int id, int originX, int originY,
                 int width, int height, int charNo, int scrollX, int scrollY,
                 const u16 *string, int color)
{
    int tiles = (width / 8) * (height / 8);
    u32 offset = (charNo - canvas->charBase) << 7;
    Font *fonts = Font_GetTable();
    MessageEntry *entry;
    FontAlign anchorX;
    FontAlign anchorY;
    FontTarget target;
    int textColor;

    MessageTable_GetEntry(messages, id);
    MIi_CpuClearFast(0, canvas->pixels + offset, width * height / 2);
    FontCanvas_Init(&target, (u16 *)(canvas->pixels + offset), width, height, 0, fonts);

    entry = MessageTable_GetEntry(messages, id);
    anchorX = entry->x;
    anchorX.pos -= scrollX + originX;
    anchorY = entry->y;
    anchorY.pos -= scrollY + originY;
    textColor = color;
    if (textColor == TEXT_COLOR_DEFAULT) {
        textColor = entry->color;
    }
    Font_DrawString(&fonts[entry->font], &target.canvas, anchorX, anchorY,
                 entry->spacingX, entry->spacingY, string, textColor);
    return tiles / 4;
}
#pragma pop
