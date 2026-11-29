// decomp: module=unk_autoload_0 addr=0x02325c88 name=Math_Distance
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

#define REG_SQRTCNT (*(vu16 *)0x040002B0)
#define REG_SQRT_RESULT (*(vu32 *)0x040002B4)
#define REG_SQRT_PARAM (*(u32 *)0x040002B8)
#define SQRT_BUSY 0x8000

int Math_Distance(int x0, int y0, int x1, int y1)
{
    x0 = x1 - x0;
    y0 = y1 - y0;
    REG_SQRT_PARAM = x0 * x0 + y0 * y0;
    while (REG_SQRTCNT & SQRT_BUSY) {
    }
    return REG_SQRT_RESULT;
}
