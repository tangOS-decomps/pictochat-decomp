#include "include/card_common.h"
#include "include/nitro/card/card.h"

// Card ROM reads start out done by the CPU.
void CARDi_InitRomReadFunc(void)
{
    G_023c10c4.readFunc = CARDi_ReadRomWithCPU;
}
