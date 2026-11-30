// decomp: module=arm7 addr=0x022d8c98 name=WlMem_Copy16
// flags: -noThumb
#include "include/wl_work_arm7.h"
#include "include/os_wram_arm7.h"

// Copies `size` bytes rounded up to whole halfwords (MIi_CpuCopy16).
void WlMem_Copy16(void *dst, const void *src, u32 size)
{
    FUN_037fea3c(src, dst, (size + 1) & ~1);
}
