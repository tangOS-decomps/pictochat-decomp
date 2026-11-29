// decomp: module=unk_autoload_0 addr=0x02320afc name=OamBuffer_LoadCharacters
#pragma optimize_for_size on
#include "include/oam_buffer.h"

extern void *FUN_0232dfe8(void *charData);
extern u32 FUN_0232dff0(void *charData);
extern void FUN_02336940(const void *src, u32 offset, u32 size);
extern void FUN_0233697c(const void *src, u32 offset, u32 size);

void OamBuffer_LoadCharacters(OamBuffer *buf, void *charData)
{
    buf->charLoads[buf->charLoadCount].charData = charData;
    buf->charLoads[buf->charLoadCount].vramOffset = buf->charVramOffset;

    if (buf == &gOamSystem.main) {
        FUN_02336940(FUN_0232dfe8(charData), buf->charVramOffset, FUN_0232dff0(charData));
    } else {
        FUN_0233697c(FUN_0232dfe8(charData), buf->charVramOffset, FUN_0232dff0(charData));
    }

    buf->charVramOffset += FUN_0232dff0(charData);
    buf->charLoadCount++;
}
