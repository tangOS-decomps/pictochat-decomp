// flags: -O4,p
#include "include/logo.h"
#include "include/nitro/mi/memory.h"

#pragma push
#pragma thumb on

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
#pragma pop

#pragma push
#pragma thumb on

// BIOS Diff16bitUnFilter.
asm void Logo_UnfilterDiff16(const void *srcp, void *destp)
{
    swi 0x18
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on

u32 Logo_StreamReadWord(const u8 *devicep);

// The stream is plain memory, so its header is just the first word.
int Logo_StreamInit(const u8 *devicep, void *ramp, const void *paramp)
{
    if (paramp != 0)
        return Logo_StreamReadWord(devicep);
    return 0;
}
#pragma pop

#pragma push
#pragma thumb on

int Logo_StreamTerminate(const u8 *devicep)
{
    return 0;
}
#pragma pop

#pragma push
#pragma thumb on

u8 Logo_StreamReadByte(const u8 *devicep)
{
    return *devicep;
}
#pragma pop

#pragma push
#pragma thumb on

u32 Logo_StreamReadWord(const u8 *devicep)
{
    return *(const u32 *)devicep;
}
#pragma pop
