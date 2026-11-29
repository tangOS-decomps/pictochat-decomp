//cpp
// decomp: module=unk_autoload_0 addr=0x0232dff4 name=SpriteData_GetFrame
#include "include/sprite_data.h"

extern "C" SpriteFrame *SpriteData_GetFrame(SpriteData *sprite, int frame)
{
    return (SpriteFrame *)((u8 *)sprite + sprite->frameOffset) + frame;
}
