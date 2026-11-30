#include "include/sprite_data.h"

u16 SpriteData_GetCellCount(SpriteData *sprite, int frame)
{
    SpriteFrame *frames = (SpriteFrame *)((u8 *)sprite + sprite->frameOffset);
    return frames[frame].cellCount;
}
