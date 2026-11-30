#include "include/card_common.h"
#include "include/nitro/card/card.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/pxi/fifo.h"

typedef struct CARDiCommandBlock {
    u8 data[0x60];
} CARDiCommandBlock;

extern CARDiCommandBlock G_023c0b40;

// The CARD library was built with these optimizer settings.
#pragma opt_common_subs off
#pragma opt_propagation off

// Points the shared command block at its buffer, clears and flushes it, then
// installs the PXI receive handler for the card tag.
// decomp: module=unk_autoload_0 addr=0x02332394 name=CARDi_InitCommand
void CARDi_InitCommand(void)
{
    CARDiCommon *cmn = CARDi_COMMON;

    cmn->cmd = (CARDiCommandArg *)&G_023c0b40;
    MIi_CpuClearFast(0, &G_023c0b40, sizeof(G_023c0b40));
    DC_FlushRange(&G_023c0b40, sizeof(G_023c0b40));
    PXI_SetFifoRecvCallback(0xb, CARDi_OnFifoRecv);
}
