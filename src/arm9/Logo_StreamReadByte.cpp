//cpp
// decomp: module=unk_autoload_0 addr=0x0232daa0 name=Logo_StreamReadByte
#pragma thumb on
#include "include/logo.h"

extern "C" u8 Logo_StreamReadByte(const u8 *devicep)
{
    return *devicep;
}
