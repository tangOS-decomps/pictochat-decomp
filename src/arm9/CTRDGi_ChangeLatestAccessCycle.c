// decomp: module=unk_autoload_0 addr=0x02332884 name=CTRDGi_ChangeLatestAccessCycle
#include "include/ctrdg_common.h"
#include "include/nitro/ctrdg/ctrdg.h"

#define reg_MI_EXMEMCNT (*(volatile u16 *)0x04000204)

// Saves the slot-2 timing fields of EXMEMCNT, then switches to the slowest
// timing (bits 2-3 = 3, bit 4 = 0). The masked values promote to int, so the
// field extractions are arithmetic shifts.
void CTRDGi_ChangeLatestAccessCycle(CTRDGRomCycle *saved)
{
    saved->c1 = (reg_MI_EXMEMCNT & 0xc) >> 2;
    saved->c2 = (reg_MI_EXMEMCNT & 0x10) >> 4;
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~0xc) | 0xc;
    reg_MI_EXMEMCNT = reg_MI_EXMEMCNT & ~0x10;
}
