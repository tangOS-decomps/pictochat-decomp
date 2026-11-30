// decomp: module=unk_autoload_0 addr=0x02332370 name=CARD_Enable
#include "include/card_common.h"
#include "include/nitro/card/card.h"

// Allows card access; CARD_Init turns it on when the program booted from a card.
void CARD_Enable(u32 enable)
{
    G_023c0b34 = enable;
}
