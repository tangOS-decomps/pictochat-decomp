// decomp: module=unk_autoload_0 addr=0x0233256c name=CARDi_StartReadPage
#include "include/nds/types.h"
#include "include/nitro/card/card.h"

#define reg_MI_MCCNT1 (*(volatile u32 *)0x040001a4)

#define CARD_ROMCMD_READ_PAGE 0xb7
#define CARD_ROM_CTRL_PAGE_SIZE_MASK 0x07000000
#define CARD_ROM_CTRL_START_PAGE1 0xa1000000    // start, 1 page (512 bytes), reset released

// Bus timing for normal reads, from the card's ROM header copy.
extern u32 G_02fffae0;

// Starts reading one 512-byte page of card ROM at offset.
void CARDi_StartReadPage(u32 offset)
{
    CARDi_SetRomOp(CARD_ROMCMD_READ_PAGE, offset);
    reg_MI_MCCNT1 = (G_02fffae0 & ~CARD_ROM_CTRL_PAGE_SIZE_MASK) | CARD_ROM_CTRL_START_PAGE1;
}
