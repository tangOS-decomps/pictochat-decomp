#include "include/nitro/os/protectionRegion.h"

unsigned int OS_DisableProtectionUnit(void){
    unsigned int v;
    asm { mrc p15,0,v,c1,c0,0 }
    asm { bic v,v,#1 }
    asm { mcr p15,0,v,c1,c0,0 }
    return v;
}
