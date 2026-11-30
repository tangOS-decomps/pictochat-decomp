// decomp: module=unk_autoload_0 addr=0x02331804 name=OS_SetDPermissionsForProtectionRegion
#include "include/os_protection_region.h"
#include "include/nitro/os/protectionRegion.h"
void OS_SetDPermissionsForProtectionRegion(unsigned int clear_mask, unsigned int set_mask) {
    unsigned int v;
    asm { mrc p15,0,v,c5,c0,2 }
    asm { bic v,v,clear_mask }
    asm { orr v,v,set_mask }
    asm { mcr p15,0,v,c5,c0,2 }
}
