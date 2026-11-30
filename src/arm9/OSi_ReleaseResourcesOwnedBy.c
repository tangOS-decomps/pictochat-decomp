// decomp: module=unk_autoload_0 addr=0x0233221c name=OSi_ReleaseResourcesOwnedBy
#include "include/nds/types.h"
#include "include/nitro/math/math.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"

#define OS_RESOURCE_COUNT 9

extern u32 G_023c0b14;
extern u16 G_023c0b18[OS_RESOURCE_COUNT];

// Frees every resource in mask that is held by owner.
void OSi_ReleaseResourcesOwnedBy(u32 mask, u16 owner)
{
    u32 enabled = OS_DisableInterrupts();
    u32 pending = mask & G_023c0b14 & 0x1ff;

    for (;;) {
        int bit = 31 - MATH_CountLeadingZerosFunc(pending);
        u32 keep;
        if (bit < 0)
            break;
        keep = ~(1 << bit);
        pending &= keep;
        if (owner == G_023c0b18[bit]) {
            G_023c0b18[bit] = 0;
            G_023c0b14 &= keep;
        }
    }
    OS_RestoreInterrupts(enabled);
}
