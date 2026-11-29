// decomp: module=unk_autoload_0 addr=0x02320afc name=OamBuffer_LoadCharacters
#pragma optimize_for_size on
#include "include/oam_buffer.h"

extern void *CharData_GetPixels(void *charData);
extern u32 CharData_GetSize(void *charData);
extern void GX_LoadOBJ(const void *src, u32 offset, u32 size);
extern void GXS_LoadOBJ(const void *src, u32 offset, u32 size);

void OamBuffer_LoadCharacters(OamBuffer *buf, void *charData)
{
    buf->charLoads[buf->charLoadCount].charData = charData;
    buf->charLoads[buf->charLoadCount].vramOffset = buf->charVramOffset;

    if (buf == &G_0236c8a8.main) {
        GX_LoadOBJ(CharData_GetPixels(charData), buf->charVramOffset, CharData_GetSize(charData));
    } else {
        GXS_LoadOBJ(CharData_GetPixels(charData), buf->charVramOffset, CharData_GetSize(charData));
    }

    buf->charVramOffset += CharData_GetSize(charData);
    buf->charLoadCount++;
}
