//cpp
// decomp: module=unk_autoload_0 addr=0x0232dfd0 name=SpriteData_GetCells
#include "include/sprite_data.h"

extern "C" SpriteCell *SpriteData_GetCells(SpriteData *sprite, int frame)
{
    SpriteCell *cells = (SpriteCell *)((u8 *)sprite + sprite->cellOffset);
    SpriteFrame *frames = (SpriteFrame *)((u8 *)sprite + sprite->frameOffset);
    u16 first = frames[frame].firstCell;
    return &cells[first];
}
