//cpp
// decomp: module=unk_autoload_0 addr=0x023317e4 name=OS_EnableDCacheForProtectionRegion
// flags: -noThumb

// Sets the given bits in CP15 c2,c0,0 - the instruction-cacheable configuration
// register. See OS_EnableICacheForProtectionRegion.

extern "C" void OS_EnableDCacheForProtectionRegion(unsigned int mask) {
    unsigned int v;
    asm { mrc p15,0,v,c2,c0,0 }
    asm { orr v,v,mask }
    asm { mcr p15,0,v,c2,c0,0 }
}
