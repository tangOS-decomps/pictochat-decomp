// flags: -O4,p
#include "include/sprite_data.h"

u16 SpriteData_GetCellCount(SpriteData *sprite, int frame)
{
    SpriteFrame *frames = (SpriteFrame *)((u8 *)sprite + sprite->frameOffset);
    return frames[frame].cellCount;
}

SpriteCell *SpriteData_GetCells(SpriteData *sprite, int frame)
{
    SpriteCell *cells = (SpriteCell *)((u8 *)sprite + sprite->cellOffset);
    SpriteFrame *frames = (SpriteFrame *)((u8 *)sprite + sprite->frameOffset);
    u16 first = frames[frame].firstCell;
    return &cells[first];
}

void *CharData_GetPixels(CharData *charData)
{
    return (u8 *)charData + charData->pixelOffset;
}

u32 CharData_GetSize(CharData *charData)
{
    return charData->pixelSize;
}

SpriteFrame *SpriteData_GetFrame(SpriteData *sprite, int frame)
{
    return (SpriteFrame *)((u8 *)sprite + sprite->frameOffset) + frame;
}
