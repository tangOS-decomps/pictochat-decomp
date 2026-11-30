// decomp: module=unk_autoload_0 addr=0x0232c838 name=WM_GetAID
#include "include/wm_system.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

u16 WM_GetAID(void)
{
    u32 saved = OS_DisableInterrupts();
    u16 value;

    if (G_023bd8a0.wm9buf != NULL) {
        value = G_023bd8a0.wm9buf->myAid;
    } else {
        value = 0;
    }
    OS_RestoreInterrupts(saved);
    return value;
}

