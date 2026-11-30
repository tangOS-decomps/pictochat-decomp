#pragma thumb on
#include "include/logo.h"

u32 Logo_StreamReadWord(const u8 *devicep)
{
    return *(const u32 *)devicep;
}
