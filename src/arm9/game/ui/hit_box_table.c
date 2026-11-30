// flags: -O4,p
#include "include/hit_box.h"

u16 HitBoxTable_GetCount(const HitBoxTable *table)
{
    return table->count;
}

#pragma push
#pragma thumb on

// Index of the first box containing (x, y), or -1.
int HitBoxTable_FindAt(const HitBoxTable *table, int x, int y)
{
    const HitBox *box = table->boxes;
    int i;

    for (i = 0; i < HitBoxTable_GetCount(table); i++, box++) {
        int left = Font_GetStartX(box->x, ((u32)box->size << 24) >> 24);
        int top = Font_GetStartY(box->y, ((u32)box->size << 16) >> 24);
        int right = left + (((u32)box->size << 24) >> 24);
        int bottom = top + (((u32)box->size << 16) >> 24);
        if (left <= x && x <= right && top <= y && y <= bottom)
            return i;
    }
    return -1;
}
#pragma pop
