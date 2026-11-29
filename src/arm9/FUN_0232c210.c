// decomp: module=unk_autoload_0 addr=0x0232c210 name=FUN_0232c210
#include "include/wm_system.h"

#pragma thumb on

u32 FUN_0232c22c(void *sysBuf, u16 dmaNo, u32 mask);

u32 FUN_0232c210(void *sysBuf, u16 dmaNo)
{
    u32 result = FUN_0232c22c(sysBuf, dmaNo, 0xf00);

    if (result == WM_ERRCODE_SUCCESS) {
        G_023bd8a0.wm9buf->scanOnly = FALSE;
    }
    return result;
}
