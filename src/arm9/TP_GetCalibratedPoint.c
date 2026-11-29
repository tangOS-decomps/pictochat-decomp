// decomp: module=unk_autoload_0 addr=0x02338f74 name=TP_GetCalibratedPoint
// Converts a raw touch sample to screen pixels with the installed
// calibration, clamping to the 256x192 screen. Copies as-is when there is none.

#include "include/tp.h"
#include "include/nitro/spi/tp.h"

#pragma thumb on

#define GX_LCD_SIZE_X 256
#define GX_LCD_SIZE_Y 192

void TP_GetCalibratedPoint(TPData *disp, const TPData *raw)
{
    TPiCalibrateParam *cal;

    if (!G_023c3528.calibrate_flg) {
        *disp = *raw;
        return;
    }

    disp->touch = raw->touch;
    disp->validity = raw->validity;

    if (raw->touch == 0) {
        disp->x = 0;
        disp->y = 0;
        return;
    }

    cal = &G_023c3528.calibrate;

    disp->x = (u16)((((s64)(raw->x << 2) - cal->x0) * cal->xDotSizeInv) >> 22);
    if ((s16)disp->x < 0) {
        disp->x = 0;
    } else if ((s16)disp->x > GX_LCD_SIZE_X - 1) {
        disp->x = GX_LCD_SIZE_X - 1;
    }

    disp->y = (u16)((((s64)(raw->y << 2) - cal->y0) * cal->yDotSizeInv) >> 22);
    if ((s16)disp->y < 0) {
        disp->y = 0;
    } else if ((s16)disp->y > GX_LCD_SIZE_Y - 1) {
        disp->y = GX_LCD_SIZE_Y - 1;
    }
}
