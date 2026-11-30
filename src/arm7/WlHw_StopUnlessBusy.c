// decomp: module=arm7 addr=0x022d80f8 name=WlHw_StopUnlessBusy
// flags: -O4,s -noThumb
#include "include/nds/types.h"
#include "include/os_wram_arm7.h"

extern volatile u16 G_04808094;

void WlHw_StopUnlessBusy(void)
{
    if ((G_04808094 & 0x8000) == 0) {
        FUN_037c8430();
    }
}
