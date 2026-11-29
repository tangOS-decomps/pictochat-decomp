//cpp
// decomp: module=unk_autoload_0 addr=0x0232dfc0 name=SpriteData_GetCellCount
#include "include/sprite_data.h"

extern "C" u16 SpriteData_GetCellCount(SpriteData *sprite, int frame)
{
    SpriteFrame *frames = (SpriteFrame *)((u8 *)sprite + sprite->frameOffset);
    return frames[frame].cellCount;
}
