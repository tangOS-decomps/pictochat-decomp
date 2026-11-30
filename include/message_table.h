#ifndef MESSAGE_TABLE_H
#define MESSAGE_TABLE_H

#include "include/sprite_anim.h"
#include "include/font.h"

/* One 12-byte entry of a message table: where and how a string is drawn. */
typedef struct MessageEntry {
    FontAlign x;            /* 0x0 */
    FontAlign y;            /* 0x2 */
    s16 spacingX : 8;       /* 0x4: extra pixels between characters */
    s16 spacingY : 8;       /*      extra pixels between lines */
    u16 color : 8;          /* 0x6: default text color */
    u16 palette : 4;
    u16 font : 4;
    u32 stringOffset;       /* 0x8: from the start of the table, 0 for none */
} MessageEntry;

typedef struct MessageTable {
    u8 unk_00[6];
    u16 count;              /* 0x6 */
    MessageEntry entries[1];    /* 0x8 */
} MessageTable;

MessageEntry *MessageTable_GetEntry(MessageTable *table, int id);
void MessageTable_MeasureText(MessageTable *table, int id, int *x, int *y, int *width, int *height,
                              const u16 *string);

#endif
