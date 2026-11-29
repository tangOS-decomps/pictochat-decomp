// decomp: module=unk_autoload_0 addr=0x02325c2c name=DrawCanvas_IsBlank
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

BOOL DrawCanvas_IsBlank(const u32 *buffer, int size)
{
    size = (size + 3) >> 2;
    while (size-- != 0) {
        if (*buffer != 0) {
            return FALSE;
        }
        buffer++;
    }
    return TRUE;
}
