#ifndef MESSAGE_TABLE_H
#define MESSAGE_TABLE_H

#include "include/sprite_anim.h"

/* One font descriptor in the font table (0x20 bytes). */
typedef struct Font {
    u8 unk_0[0x20];
} Font;

/* One 12-byte entry of a message table: where and how a string is drawn. */
typedef struct MessageEntry {
    SpriteAnchor x;         /* 0x0 */
    SpriteAnchor y;         /* 0x2 */
    s16 spacingX : 8;       /* 0x4: extra pixels between characters */
    s16 spacingY : 8;       /*      extra pixels between lines */
    u16 color : 8;          /* 0x6: default text color */
    u16 palette : 4;
    u16 font : 4;
    u32 stringOffset;       /* 0x8: from the start of the table, 0 for none */
} MessageEntry;

#endif
