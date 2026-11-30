#include "include/sprite_data.h"

SpriteCell *SpriteData_GetCells(SpriteData *sprite, int frame)
{
    SpriteCell *cells = (SpriteCell *)((u8 *)sprite + sprite->cellOffset);
    SpriteFrame *frames = (SpriteFrame *)((u8 *)sprite + sprite->frameOffset);
    u16 first = frames[frame].firstCell;
    return &cells[first];
}
