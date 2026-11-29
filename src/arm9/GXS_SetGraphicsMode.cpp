//cpp
// decomp: module=unk_autoload_0 addr=0x023363f0 name=GXS_SetGraphicsMode
// Sets the sub engine's BG mode (DB_DISPCNT bits 0-2).

#pragma thumb on
#include "include/nds/types.h"

extern "C" void GXS_SetGraphicsMode(u32 bgMode)
{
    REG32(0x04001000) = (REG32(0x04001000) & ~7) | bgMode;
}
