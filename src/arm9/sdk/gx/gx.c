// flags: -O4,p
#include "include/gx_state.h"
#include "include/os_spinlock.h"
#include "include/nitro/gx/gx.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/spinlock.h"
#include "include/nitro/os/system.h"
#include "include/nitro/spi/pm.h"
#include "include/nds/types.h"
#include "include/screen_fade.h"

#pragma push
#pragma thumb on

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
#pragma pop

#pragma push
#pragma thumb on
s32 GX_VBlankIntr(BOOL enable)
{
    volatile unsigned short *reg = (volatile unsigned short *)0x04000004;
    s32 old = *reg & 8;
    if (enable != 0) {
        *reg = *reg | 8;
    } else {
        *reg = *reg & ~8;
    }
    return old;
}
#pragma pop

#pragma push
// Turns the display off: parks the two-bit display mode from DISPCNT so
// GX_DispOn can restore it, clears it there, and tail-calls PMi_MarkLCDOn.

#pragma thumb on

void GX_DispOff(void)
{
    u32 cnt = REG32(REG_DISPCNT);

    G_0236a178.isDispOn = FALSE;
    G_023c1910.dispMode = (u16)((cnt & DISPCNT_MODE_MASK) >> DISPCNT_MODE_SHIFT);
    REG32(REG_DISPCNT) = cnt & ~DISPCNT_MODE_MASK;
    PMi_MarkLCDOn();
}
#pragma pop

#pragma push
#pragma thumb on

void GX_DispOn(void)
{
    G_0236a178.isDispOn = TRUE;
    if (G_023c1910.dispMode != 0) {
        REG32(REG_DISPCNT) = (REG32(REG_DISPCNT) & ~DISPCNT_MODE_MASK) | (G_023c1910.dispMode << DISPCNT_MODE_SHIFT);
    } else {
        REG32(REG_DISPCNT) = REG32(REG_DISPCNT) | 0x10000;
    }
}
#pragma pop

#pragma push
#pragma thumb on

void GX_SetGraphicsMode(u32 dispMode, u32 bgMode, u32 bg0As3d)
{
    u32 cnt = REG32(REG_DISPCNT);

    G_023c1910.dispMode = (u16)dispMode;
    if (!G_0236a178.isDispOn) {
        dispMode = 0;
    }
    REG32(REG_DISPCNT) = (cnt & 0xFFF0FFF0) | (dispMode << DISPCNT_MODE_SHIFT) | bgMode | (bg0As3d << 3);
    if (G_023c1910.dispMode == 0) {
        G_0236a178.isDispOn = FALSE;
    }
}
#pragma pop

#pragma push
// Sets the sub engine's BG mode (DB_DISPCNT bits 0-2).

#pragma thumb on

void GXS_SetGraphicsMode(u32 bgMode)
{
    REG32(0x04001000) = (REG32(0x04001000) & ~7) | bgMode;
}
#pragma pop

#pragma push
// Writes a MASTER_BRIGHT register: 0 turns it off, a positive level selects
// brighten (bit 14) and a negative one darken (bit 15) with the magnitude.

#pragma thumb on
void GXx_SetMasterBrightness_(volatile unsigned short *reg, int brightness)
{
    if (brightness == 0) {
        *reg = 0;
        return;
    }
    if (brightness > 0) {
        *reg = (unsigned short)(brightness | 0x4000);
        return;
    }
    *reg = (unsigned short)(-brightness | 0x8000);
}
#pragma pop
