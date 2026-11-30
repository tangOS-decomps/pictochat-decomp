#ifndef TEXT_SPRITE_H
#define TEXT_SPRITE_H

#include "include/text_canvas.h"

/* A line of text rendered into a TextCanvas and shown as a grid of OBJ cells. */
typedef struct TextSprite {
    NNSFndLink link;        /* 0x00: in TextCanvas.sprites */
    u16 x;                  /* 0x08: anchored text position */
    u16 y;                  /* 0x0a */
    u16 width;              /* 0x0c: text size in pixels */
    u16 height;             /* 0x0e */
    u32 objSize;            /* 0x10: OBJ shape | size attribute bits of one cell */
    u16 charNo;             /* 0x14: first OBJ char name in VRAM */
    u16 palette;            /* 0x16 */
    u16 cellsX;             /* 0x18 */
    u16 cellsY;             /* 0x1a */
    u16 stringId;           /* 0x1c: 0xFFFF when the message table is used */
    u16 messageId;          /* 0x1e */
    void *messages;         /* 0x20 */
    TextCanvas *canvas;     /* 0x24 */
    u8 loaded;              /* 0x28: characters are in VRAM */
    u8 unk_29[0x17];        /* size 0x40: Dialog holds three back to back */
} TextSprite;

#define STRING_ID_NONE 0xFFFF      /* TextSprite.stringId when the message table is used */
#define TEXT_COLOR_DEFAULT (-1)

void TextSprite_Init(TextCanvas *canvas, TextSprite *sprite, void *messages, int id, int stringId, const u16 *string,
                     BOOL allocate, int color);
void TextSprite_Create(TextCanvas *canvas, TextSprite *sprite, void *messages, int id);
void TextSprite_CreateFromString(TextCanvas *canvas, TextSprite *sprite, void *messages, int stringId);
void TextSprite_SetString(TextSprite *sprite, void *messages, int stringId);
void TextCanvas_LoadPendingSprites(TextCanvas *canvas);
void TextSprite_SetMessage(TextSprite *sprite, void *messages, int id);
void TextSprite_SetText(TextSprite *sprite, const u16 *string);
void FUN_023210c8(TextSprite *sprite, int x, int y, int priority, int objMode);  /* not matched yet; draws it */

#endif
