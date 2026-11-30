// decomp: module=unk_autoload_0 addr=0x023328b8 name=CTRDGi_RestoreAccessCycle
#include "include/ctrdg_common.h"
#include "include/nitro/ctrdg/ctrdg.h"

#define reg_MI_EXMEMCNT (*(volatile u16 *)0x04000204)

// Puts back the slot-2 timing saved by CTRDGi_ChangeLatestAccessCycle.
// The parameter is volatile and each field is read into a local before its
// read-modify-write; without either the loads move and the registers change.
void CTRDGi_RestoreAccessCycle(volatile CTRDGRomCycle *saved)
{
    int c1, c2;

    c1 = saved->c1;
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~0xc) | (c1 << 2);
    c2 = saved->c2;
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~0x10) | (c2 << 4);
}
