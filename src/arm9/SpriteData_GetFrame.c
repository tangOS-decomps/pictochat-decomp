#include "include/sprite_data.h"

SpriteFrame *SpriteData_GetFrame(SpriteData *sprite, int frame)
{
    return (SpriteFrame *)((u8 *)sprite + sprite->frameOffset) + frame;
}
