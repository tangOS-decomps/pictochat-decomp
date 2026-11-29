//cpp
// decomp: module=unk_autoload_0 addr=0x0232c85c name=WM_GetConnectedAIDs
#include "include/wm_system.h"

#pragma thumb on

namespace IRQ {
u32 Disable();
void Restore(u32 saved);
}

extern "C" {

u16 WM_GetConnectedAIDs(void)
{
    u32 saved = IRQ::Disable();
    u32 value;

    if (G_023bd8a0.wm9buf != NULL) {
        value = G_023bd8a0.wm9buf->connectedAidBitmap;
    } else {
        value = 0;
    }
    IRQ::Restore(saved);
    return value;
}

}
