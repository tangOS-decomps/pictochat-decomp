// decomp: module=arm7 addr=0x022dc0cc name=WlWork_ClearPendingJob
// flags: -O4,p -noThumb
#include "include/os_wram_arm7.h"

extern unsigned char *G_0380fff4;

void WlWork_ClearPendingJob(void)
{
    FUN_037fea24(0, G_0380fff4 + 0x404, 0x20);
}
