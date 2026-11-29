#include "include/card_common.h"

typedef struct CARDiCommandBlock {
    u8 data[0x60];
} CARDiCommandBlock;

extern CARDiCommandBlock G_023c0b40;

void FUN_0233746c(u32 value, void *dst, u32 size);
void DC_FlushRange(void *start, u32 size);
void FUN_023382ac(int tag, void (*callback)(u32 tag, u32 data, BOOL err));
void CARDi_OnFifoRecv(u32 tag, u32 data, BOOL err);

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
    FUN_0233746c(0, &G_023c0b40, sizeof(G_023c0b40));
    DC_FlushRange(&G_023c0b40, sizeof(G_023c0b40));
    FUN_023382ac(0xb, CARDi_OnFifoRecv);
}
