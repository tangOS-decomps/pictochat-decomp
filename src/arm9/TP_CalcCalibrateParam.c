// decomp: module=unk_autoload_0 addr=0x02338df8 name=TP_CalcCalibrateParam
// Derives a calibration from two touched reference points: the screen
// distance between them over the raw distance gives the dot size, and the
// midpoint gives the origin. Returns 1 if any input or result is out of range.

#include "include/tp.h"
#include "include/cp_div.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/spi/tp.h"

#pragma thumb on

#define TP_RAW_MAX    0x1000
#define GX_LCD_SIZE_X 256
#define GX_LCD_SIZE_Y 192

#define IN_S16_RANGE(x) ((x) < 0x8000 && (x) >= -0x8000)

u32 TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1,
                 u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2)
{
    s32 rx_width;
    s32 dx_width;
    s32 ry_width;
    s32 dy_width;
    s32 tmp32;
    u32 enabled;

    if (raw_x1 >= TP_RAW_MAX || raw_y1 >= TP_RAW_MAX || raw_x2 >= TP_RAW_MAX || raw_y2 >= TP_RAW_MAX) {
        return 1;
    }
    if (dx1 >= GX_LCD_SIZE_X || dx2 >= GX_LCD_SIZE_X || dy1 >= GX_LCD_SIZE_Y || dy2 >= GX_LCD_SIZE_Y) {
        return 1;
    }
    if (dx1 == dx2 || dy1 == dy2 || raw_x1 == raw_x2 || raw_y1 == raw_y2) {
        return 1;
    }

    enabled = OS_DisableInterrupts();

    // xDotSize = (raw width << 8) / screen width
    rx_width = raw_x1 - raw_x2;
    dx_width = dx1 - dx2;
    CP_SetDiv32_32((u32)rx_width << 8, (u32)dx_width);

    ry_width = raw_y1 - raw_y2;
    dy_width = dy1 - dy2;
    tmp32 = (s32)CP_GetDivResult32();

    CP_SetDiv32_32((u32)ry_width << 8, (u32)dy_width);

    if (!IN_S16_RANGE(tmp32)) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    calibrate->xDotSize = (s16)tmp32;
    tmp32 = (s16)((((raw_x1 + raw_x2) << 8) - (dx1 + dx2) * calibrate->xDotSize) >> 7);
    if (!IN_S16_RANGE(tmp32)) {
        OS_RestoreInterrupts(enabled);
        return 1;
    }
    calibrate->x0 = (s16)tmp32;

    tmp32 = (s32)CP_GetDivResult32();
    OS_RestoreInterrupts(enabled);

    if (!IN_S16_RANGE(tmp32)) {
        return 1;
    }
    calibrate->yDotSize = (s16)tmp32;
    tmp32 = (s16)((((raw_y1 + raw_y2) << 8) - (dy1 + dy2) * calibrate->yDotSize) >> 7);
    if (!IN_S16_RANGE(tmp32)) {
        return 1;
    }
    calibrate->y0 = (s16)tmp32;
    return 0;
}
