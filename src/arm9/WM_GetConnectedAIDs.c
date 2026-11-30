#include "include/wm_system.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

u16 WM_GetConnectedAIDs(void)
{
    u32 saved = OS_DisableInterrupts();
    u32 value;

    if (G_023bd8a0.wm9buf != NULL) {
        value = G_023bd8a0.wm9buf->connectedAidBitmap;
    } else {
        value = 0;
    }
    OS_RestoreInterrupts(saved);
    return value;
}

