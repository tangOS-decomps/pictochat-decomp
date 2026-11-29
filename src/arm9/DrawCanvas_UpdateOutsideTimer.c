// decomp: module=unk_autoload_0 addr=0x02325ce0 name=DrawCanvas_UpdateOutsideTimer
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

#define PEN_OUTSIDE_LIMIT 60

void Input_Init(void);

void DrawCanvas_UpdateOutsideTimer(DrawCanvas *canvas)
{
    if (!canvas->pen.down || DrawCanvas_IsInDrawArea(Input_GetTouchX(), Input_GetTouchY())) {
        canvas->outsideFrames = 0;
        return;
    }
    if (canvas->outsideFrames < PEN_OUTSIDE_LIMIT) {
        canvas->outsideFrames++;
        if (canvas->outsideFrames == PEN_OUTSIDE_LIMIT) {
            Input_Init();
        }
    }
}
