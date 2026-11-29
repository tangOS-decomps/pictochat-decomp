#ifndef NAME_TAG_CACHE_H
#define NAME_TAG_CACHE_H

#include "include/text_sprite.h"

#define NAME_TAG_CACHE_SIZE 10
#define NAME_TAG_NAME_LENGTH 10

/* A user name drawn once into a TextSprite and reused while it stays on screen. */
typedef struct {
    u16 name[NAME_TAG_NAME_LENGTH + 1];
    u16 pad_16;
    TextSprite sprite;      /* 0x18 */
    u8 used;                /* 0x58: slot holds a name */
    u8 seen;                /* 0x59: asked for since seen flags were last cleared */
    u8 pad_5a[2];
} NameTag;

typedef struct {
    u8 unk_0[0x4c];
    u16 colorIndex;         /* 0x4c: sender colour; bit 0 picks the frame cell */
    u16 pad_4e;
    TextSprite sprite;      /* 0x50 */
    u16 y;                  /* 0x90: top of the row in sub-screen pixels */
    u16 pad_92;
} SubTextSlot;

#define SUB_TEXT_SLOT_COUNT 16

extern NameTag G_0239f15c[NAME_TAG_CACHE_SIZE];
extern u32 G_0239f4f4;
extern SubTextSlot G_0239f4f8[SUB_TEXT_SLOT_COUNT];
extern u8 G_0233b99c[];
extern u8 G_0233b904[];

TextCanvas *TextCanvas_GetMain(void);
TextCanvas *TextCanvas_GetSub(void);
void TextSprite_Create(TextCanvas *canvas, TextSprite *sprite, void *messages, int id);
void TextSprite_SetText(TextSprite *sprite, const u16 *string);
int wcsncmp(const u16 *a, const u16 *b, u32 length);
void MIi_CpuCopyFast(const void *src, void *dest, u32 size);
void MIi_CpuClearFast(u32 value, void *dest, u32 size);

#endif
