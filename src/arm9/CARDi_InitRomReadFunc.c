// decomp: module=unk_autoload_0 addr=0x02332660 name=CARDi_InitRomReadFunc
#include "include/card_common.h"
#include "include/nitro/card/card.h"

// Card ROM reads start out done by the CPU.
void CARDi_InitRomReadFunc(void)
{
    G_023c10c4.readFunc = CARDi_ReadRomWithCPU;
}
