// decomp: module=unk_autoload_0 addr=0x02336234 name=GX_Init
#pragma thumb on
#include "include/gx_state.h"
#include "include/os_spinlock.h"
#include "include/nitro/gx/gx.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/spinlock.h"
#include "include/nitro/os/system.h"

void GX_Init(void)
{
    REG16(REG_POWCNT) |= 0x8000;
    REG16(REG_POWCNT) = (u16)((REG16(REG_POWCNT) & ~GX_POWER_ALL) | GX_POWER_ALL);
    REG16(REG_POWCNT) = (u16)(REG16(REG_POWCNT) | 1);
    GX_InitGXState();

    while (G_023c1910.vramLockId == 0) {
        s32 lockId = OS_GetLockID();
        if (lockId == -3) {
            OSi_TerminateAfterExitHook();
        }
        G_023c1910.vramLockId = (u16)lockId;
    }

    REG16(REG_DISPSTAT) = 0;
    REG32(REG_DISPCNT) = 0;
    if (G_0236a178.dmaId != GX_DMA_NOT_USE) {
        MIi_DmaFill32(G_0236a178.dmaId, (void *)REG_BG0CNT, 0, 0x60, TRUE);
        REG16(REG_MASTER_BRIGHT) = 0;
        MIi_DmaFill32(G_0236a178.dmaId, (void *)REG_DB_DISPCNT, 0, 0x70, TRUE);
    } else {
        MIi_CpuClear32(0, (void *)REG_BG0CNT, 0x60);
        REG16(REG_MASTER_BRIGHT) = 0;
        MIi_CpuClear32(0, (void *)REG_DB_DISPCNT, 0x70);
    }

    REG16(REG_BG2PA) = 0x100;
    REG16(REG_BG2PA + 6) = 0x100;
    REG16(REG_BG2PA + 0x10) = 0x100;
    REG16(REG_BG2PA + 0x16) = 0x100;
    REG16(REG_DB_BG2PA) = 0x100;
    REG16(REG_DB_BG2PA + 6) = 0x100;
    REG16(REG_DB_BG2PA + 0x10) = 0x100;
    REG16(REG_DB_BG2PA + 0x16) = 0x100;
}
