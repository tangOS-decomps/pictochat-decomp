//cpp
// decomp: module=unk_autoload_0 addr=0x02321708 name=TextSprite_LoadCharacters
#pragma optimize_for_size on
#include "include/text_sprite.h"

namespace CP15 {
void FlushDataCache(u32 addr, u32 size);
}

extern "C" {
extern void Oam_GetObjDimensions(u32 objSize, int *width, int *height);
extern void FUN_02336940(const void *src, u32 offset, u32 size);
extern void FUN_0233697c(const void *src, u32 offset, u32 size);

void TextSprite_LoadCharacters(TextSprite *sprite)
{
    u32 srcOffset = (sprite->charNo - sprite->canvas->charBase) << 7;
    u32 destOffset = sprite->charNo << 7;
    int width;
    int height;
    int size;

    Oam_GetObjDimensions(sprite->objSize, &width, &height);
    size = width * height * sprite->cellsX * sprite->cellsY / 2;
    CP15::FlushDataCache((u32)(sprite->canvas->pixels + srcOffset), size);
    if (sprite->canvas->isMainScreen) {
        FUN_02336940(sprite->canvas->pixels + srcOffset, destOffset, size);
    } else {
        FUN_0233697c(sprite->canvas->pixels + srcOffset, destOffset, size);
    }
    sprite->loaded = TRUE;
}
}
