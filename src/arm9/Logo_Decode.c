// decomp: module=unk_autoload_0 addr=0x0232d9fc name=Logo_Decode
#pragma thumb on
#include "include/logo.h"
#include "include/nitro/mi/memory.h"

#define LOGO_TILE_BYTES 0x340   // 26 4bpp tiles

// Expands the logo into buffer with its set pixels as palette index color,
// then copies the tiles to dst.
void Logo_Decode(const void *logo, void *dst, u32 color, void *buffer)
{
    u8 work[0x100];

    logoUnpackParam.destOffset = color - 1;
    FUN_0232da34(logo, buffer, work);
    MIi_CpuCopyFast(buffer, dst, LOGO_TILE_BYTES);
}
