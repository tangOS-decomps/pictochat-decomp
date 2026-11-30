// decomp: module=unk_autoload_0 addr=0x023317d4 name=OS_DisableICacheForProtectionRegion
#include "include/os_protection_region.h"
#include "include/nitro/os/protectionRegion.h"
// flags: -noThumb

// Clears the given bits in CP15 c2,c0,1. See OS_EnableICacheForProtectionRegion.

void OS_DisableICacheForProtectionRegion(unsigned int mask) {
    unsigned int v;
    asm { mrc p15,0,v,c2,c0,1 }
    asm { bic v,v,mask }
    asm { mcr p15,0,v,c2,c0,1 }
}
