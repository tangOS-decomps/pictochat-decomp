// decomp: module=unk_autoload_0 addr=0x02325c4c name=DrawCanvas_IsInDrawArea
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

BOOL DrawCanvas_IsInDrawArea(int x, int y)
{
    if (x >= DRAW_AREA_LEFT && x < DRAW_AREA_RIGHT && y >= DRAW_AREA_TOP && y < DRAW_AREA_BOTTOM) {
        /* the sender's name tag covers the top-left corner */
        if (y < DRAW_AREA_TOP + NAME_TAG_HEIGHT && x < NameTag_GetWidth() + DRAW_AREA_LEFT) {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}
