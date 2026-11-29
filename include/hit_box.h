#ifndef HIT_BOX_H
#define HIT_BOX_H

// Table of screen boxes, each placed with the same anchor words the text code
// uses (FontAlign), for finding which box a point falls in.

#include "include/font.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct HitBox {
    FontAlign x;
    FontAlign y;
    u16 size;               // width in the low byte, height in the high byte
} HitBox;

typedef struct HitBoxTable {
    u8 unk_00[6];
    u16 count;              // 0x06
    HitBox boxes[1];        // 0x08
} HitBoxTable;

u16 HitBoxTable_GetCount(const HitBoxTable *table);
int HitBoxTable_FindAt(const HitBoxTable *table, int x, int y);

#ifdef __cplusplus
}
#endif

#endif // HIT_BOX_H
