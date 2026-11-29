//cpp
// decomp: module=unk_autoload_0 addr=0x0232c838 name=FUN_0232c838
#include "include/wm_system.h"

#pragma thumb on

namespace IRQ {
u32 Disable();
void Restore(u32 saved);
}

extern "C" {

u16 FUN_0232c838(void)
{
    u32 saved = IRQ::Disable();
    u16 value;

    if (G_023bd8a0.wm9buf != NULL) {
        value = G_023bd8a0.wm9buf->unk_150;
    } else {
        value = 0;
    }
    IRQ::Restore(saved);
    return value;
}

}
