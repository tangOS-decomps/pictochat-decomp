// decomp: module=unk_autoload_0 addr=0x02331818 name=OS_EnableWriteBufferForProtectionRegion
#include "include/os_protection_region.h"
#include "include/nitro/os/protectionRegion.h"
// flags: -noThumb

// Sets the given bits in CP15 c3,c0,0 - the domain access control register.
// See OS_EnableICacheForProtectionRegion.

void OS_EnableWriteBufferForProtectionRegion(unsigned int mask) {
    unsigned int v;
    asm { mrc p15,0,v,c3,c0,0 }
    asm { orr v,v,mask }
    asm { mcr p15,0,v,c3,c0,0 }
}
