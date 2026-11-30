// decomp: module=unk_autoload_0 addr=0x023370e8 name=GX_DisableBankForX_
#pragma thumb on
#include "include/gx_state.h"
#include "include/nitro/gx/gx_vramcnt.h"
#include "include/nitro/os/system.h"

u32 GX_DisableBankForX_(u16 *banks)
{
    u32 vram = *banks;

    *banks = 0;
    if (vram & 0x001) REG8(0x04000240) = 0;
    if (vram & 0x002) REG8(0x04000241) = 0;
    if (vram & 0x004) REG8(0x04000242) = 0;
    if (vram & 0x008) REG8(0x04000243) = 0;
    if (vram & 0x010) REG8(0x04000244) = 0;
    if (vram & 0x020) REG8(0x04000245) = 0;
    if (vram & 0x040) REG8(0x04000246) = 0;
    if (vram & 0x080) REG8(0x04000248) = 0;
    if (vram & 0x100) REG8(0x04000249) = 0;
    OSi_ReleaseResourcesOwnedBy((u16)vram, G_023c1912);
    return vram;
}
