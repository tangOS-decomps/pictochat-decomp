#include "include/sprite_data.h"

void *CharData_GetPixels(CharData *charData)
{
    return (u8 *)charData + charData->pixelOffset;
}
