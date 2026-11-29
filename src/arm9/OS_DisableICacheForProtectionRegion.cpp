//cpp
// decomp: module=unk_autoload_0 addr=0x023317d4 name=OS_DisableICacheForProtectionRegion
// flags: -noThumb

// Clears the given bits in CP15 c2,c0,1. See OS_EnableICacheForProtectionRegion.

extern "C" void OS_DisableICacheForProtectionRegion(unsigned int mask) {
    unsigned int v;
    asm { mrc p15,0,v,c2,c0,1 }
    asm { bic v,v,mask }
    asm { mcr p15,0,v,c2,c0,1 }
}
