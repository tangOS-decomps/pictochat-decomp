//cpp
// decomp: module=unk_autoload_0 addr=0x0232dfe8 name=CharData_GetPixels
#include "include/sprite_data.h"

extern "C" void *CharData_GetPixels(CharData *charData)
{
    return (u8 *)charData + charData->pixelOffset;
}
