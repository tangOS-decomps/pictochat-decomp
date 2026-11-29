// decomp: module=unk_autoload_0 addr=0x02320190 name=FUN_02320190
#include "include/game_common.h"

extern u8 G_03000000[];   /* SDK_AUTOLOAD_DTCM_START */
#define HW_DTCM ((u32)G_03000000)
#define HW_INTR_CHECK_BUF (HW_DTCM + 0x3ff8)

void FUN_02320190(void)
{
    *(vu32 *)HW_INTR_CHECK_BUF |= 1;
}
