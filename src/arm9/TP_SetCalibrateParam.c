// decomp: module=unk_autoload_0 addr=0x02338cbc name=TP_SetCalibrateParam
// Installs a calibration, precomputing 1 << 28 / dotSize with the hardware
// divider so later conversions only multiply. NULL turns calibration off.

#include "include/tp.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/spi/tp.h"

#pragma thumb on

#define REG_DIVCNT       (*(volatile u16 *)0x04000280)
#define REG_DIV_NUMER_L  (*(volatile u32 *)0x04000290)
#define REG_DIV_DENOM    (*(volatile u64 *)0x04000298)
#define REG_DIV_RESULT_L (*(volatile u32 *)0x040002A0)
#define REG_DIVCNT_BUSY  0x8000
#define DIVMODE_32_32    0

static inline void CP_SetDiv32_32(u32 numer, u32 denom)
{
    REG_DIVCNT = DIVMODE_32_32;
    REG_DIV_NUMER_L = numer;
    REG_DIV_DENOM = denom;
}

static inline void CP_WaitDiv(void)
{
    while (REG_DIVCNT & REG_DIVCNT_BUSY) {
    }
}

static inline u32 CP_GetDivResult32(void)
{
    CP_WaitDiv();
    return REG_DIV_RESULT_L;
}

void TP_SetCalibrateParam(const TPCalibrateParam *param)
{
    u32 enabled;

    if (param == NULL) {
        G_023c3528.calibrate_flg = FALSE;
        return;
    }

    enabled = OS_DisableInterrupts();

    if (param->xDotSize != 0) {
        CP_SetDiv32_32(0x10000000, (u32)param->xDotSize);
        G_023c3528.calibrate.x0 = param->x0;
        G_023c3528.calibrate.xDotSize = param->xDotSize;
        G_023c3528.calibrate.xDotSizeInv = (s32)CP_GetDivResult32();
    } else {
        G_023c3528.calibrate.x0 = 0;
        G_023c3528.calibrate.xDotSize = 0;
        G_023c3528.calibrate.xDotSizeInv = 0;
    }

    if (param->yDotSize != 0) {
        CP_SetDiv32_32(0x10000000, (u32)param->yDotSize);
        G_023c3528.calibrate.y0 = param->y0;
        G_023c3528.calibrate.yDotSize = param->yDotSize;
        G_023c3528.calibrate.yDotSizeInv = (s32)CP_GetDivResult32();
    } else {
        G_023c3528.calibrate.y0 = 0;
        G_023c3528.calibrate.yDotSize = 0;
        G_023c3528.calibrate.yDotSizeInv = 0;
    }

    OS_RestoreInterrupts(enabled);
    G_023c3528.calibrate_flg = TRUE;
}
