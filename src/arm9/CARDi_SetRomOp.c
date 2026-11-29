// decomp: module=unk_autoload_0 addr=0x023324f8 name=CARDi_SetRomOp
#include "include/nds/types.h"
#include "include/nitro/card/card.h"

#define reg_MI_MCCNT0 (*(volatile u16 *)0x040001a0)
#define reg_MI_MCCMD0 (*(volatile u32 *)0x040001a8)
#define reg_MI_MCCMD1 (*(volatile u32 *)0x040001ac)
#define reg_MI_MCCNT1 (*(volatile u32 *)0x040001a4)

#define REG_MI_MCCNT0_SEL_MASK 0x2000
#define REG_MI_MCCNT0_E_MASK 0x8000
#define REG_MI_MCCNT0_I_MASK 0x4000
#define REG_MI_MCCNT1_START_MASK 0x80000000

#define MI_HToBE32(v) ((((v) & 0xff000000) >> 24) | (((v) & 0x00ff0000) >> 8) | (((v) & 0x0000ff00) << 8) | ((v) << 24))

// Puts an 8-byte card ROM command (command byte + 32-bit offset) on the bus.
void CARDi_SetRomOp(u32 command, u32 offset)
{
    u32 cmd1 = (offset >> 8) | (command << 24);
    u32 cmd2 = offset << 24;

    while ((reg_MI_MCCNT1 & REG_MI_MCCNT1_START_MASK) != 0) {
    }
    reg_MI_MCCNT0 = (u16)((reg_MI_MCCNT0 & ~REG_MI_MCCNT0_SEL_MASK) | (REG_MI_MCCNT0_E_MASK | REG_MI_MCCNT0_I_MASK));
    reg_MI_MCCMD0 = MI_HToBE32(cmd1);
    reg_MI_MCCMD1 = MI_HToBE32(cmd2);
}
