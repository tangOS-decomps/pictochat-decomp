//cpp
// decomp: module=unk_autoload_0 addr=0x0232daa4 name=Logo_StreamReadWord
#pragma thumb on
#include "include/logo.h"

extern "C" u32 Logo_StreamReadWord(const u8 *devicep)
{
    return *(const u32 *)devicep;
}
