// flags: -O4,p -noThumb
#include "include/os_protection_region.h"
#include "include/nitro/os/protectionRegion.h"

// Sets the given bits in CP15 c2,c0,1 - the data-cacheable configuration
// register. mrc/mcr have no C spelling, so this is one of the sanctioned inline
// asm cases (fixed hardware-register programming, not application logic). It sits
// immediately after CP15_DisableMPU in the same accessor block.

void OS_EnableICacheForProtectionRegion(unsigned int mask) {
    unsigned int v;
    asm { mrc p15,0,v,c2,c0,1 }
    asm { orr v,v,mask }
    asm { mcr p15,0,v,c2,c0,1 }
}

// Clears the given bits in CP15 c2,c0,1. See OS_EnableICacheForProtectionRegion.

void OS_DisableICacheForProtectionRegion(unsigned int mask) {
    unsigned int v;
    asm { mrc p15,0,v,c2,c0,1 }
    asm { bic v,v,mask }
    asm { mcr p15,0,v,c2,c0,1 }
}

// Sets the given bits in CP15 c2,c0,0 - the instruction-cacheable configuration
// register. See OS_EnableICacheForProtectionRegion.

void OS_EnableDCacheForProtectionRegion(unsigned int mask) {
    unsigned int v;
    asm { mrc p15,0,v,c2,c0,0 }
    asm { orr v,v,mask }
    asm { mcr p15,0,v,c2,c0,0 }
}

// Clears the given bits in CP15 c2,c0,0. See OS_EnableICacheForProtectionRegion.

void OS_DisableDCacheForProtectionRegion(unsigned int mask) {
    unsigned int v;
    asm { mrc p15,0,v,c2,c0,0 }
    asm { bic v,v,mask }
    asm { mcr p15,0,v,c2,c0,0 }
}
