// decomp: module=unk_autoload_0 addr=0x02321708 name=TextSprite_LoadCharacters
#pragma optimize_for_size on
#include "include/text_sprite.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/os/cache.h"

extern void Oam_GetObjDimensions(u32 objSize, int *width, int *height);

void TextSprite_LoadCharacters(TextSprite *sprite)
{
    u32 srcOffset = (sprite->charNo - sprite->canvas->charBase) << 7;
    u32 destOffset = sprite->charNo << 7;
    int width;
    int height;
    int size;

    Oam_GetObjDimensions(sprite->objSize, &width, &height);
    size = width * height * sprite->cellsX * sprite->cellsY / 2;
    DC_StoreRange((sprite->canvas->pixels + srcOffset), size);
    if (sprite->canvas->isMainScreen) {
        GX_LoadOBJ(sprite->canvas->pixels + srcOffset, destOffset, size);
    } else {
        GXS_LoadOBJ(sprite->canvas->pixels + srcOffset, destOffset, size);
    }
    sprite->loaded = TRUE;
}
