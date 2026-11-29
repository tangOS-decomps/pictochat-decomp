// decomp: module=unk_autoload_0 addr=0x02320190 name=Boot_VBlankIntr
#include "include/game_common.h"

extern u8 G_03000000[];   /* SDK_AUTOLOAD_DTCM_START */
#define HW_DTCM ((u32)G_03000000)
#define HW_INTR_CHECK_BUF (HW_DTCM + 0x3ff8)

void Boot_VBlankIntr(void)
{
    *(vu32 *)HW_INTR_CHECK_BUF |= 1;
}
