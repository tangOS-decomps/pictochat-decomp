#include "include/wm_system.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

int WM_Init(void *sysBuf, u16 dmaNo)
{
    int result = WMi_InitCore(sysBuf, dmaNo, 0xf00);

    if (result == WM_ERRCODE_SUCCESS) {
        G_023bd8a0.wm9buf->scanOnlyFlag = FALSE;
    }
    return result;
}
