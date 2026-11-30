// decomp: module=unk_autoload_0 addr=0x02331828 name=OS_DisableWriteBufferForProtectionRegion
#include "include/os_protection_region.h"
#include "include/nitro/os/protectionRegion.h"
// flags: -noThumb

// Clears the given bits in CP15 c3,c0,0. See OS_EnableICacheForProtectionRegion.

void OS_DisableWriteBufferForProtectionRegion(unsigned int mask) {
    unsigned int v;
    asm { mrc p15,0,v,c3,c0,0 }
    asm { bic v,v,mask }
    asm { mcr p15,0,v,c3,c0,0 }
}
