// decomp: module=unk_autoload_0 addr=0x0232c884 name=FUN_0232c884
#include "include/wm_system.h"

#pragma thumb on

extern u8 G_023bd8a8[];         /* the same block from +8, as the callee sees it */

void FUN_0232c8b8(void);
void FUN_02339878(void *block, u32 value);

void FUN_0232c884(void)
{
    G_023bd8a0.unk_8 = FUN_0232c8b8;
    G_023bd8a0.unk_c = 0;
    FUN_02339878(G_023bd8a8, 1000);
}
