// decomp: module=unk_autoload_0 addr=0x02325408 name=DrawCanvas_UpdatePen
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

/*
 * Pen input for the drawing area: a new touch inside the canvas starts a stroke,
 * and while the pen stays down every frame draws a line from the last touch point
 * to the new one, stepping along the longer axis with a 20.12 fixed-point slope.
 */
void DrawCanvas_UpdatePen(DrawCanvas *canvas, int unused)
{
    int x1;
    int y1;
    int slopeY;
    int accY;
    int stepY;
    int slopeX;
    int accX;
    int stepX;
    BOOL forwardY;
    BOOL forwardX;
    int x0;
    int y0;
    int temp;
    int dx;
    int dy;

    if (Input_IsTouching()) {
        if (Input_GetTouchState() == TOUCH_STATE_PRESSED && DrawCanvas_IsInDrawArea(Input_GetTouchX(), Input_GetTouchY())) {
            canvas->pen.down = TRUE;
            PenSound_Start(canvas->pen.tool == PEN_TOOL_PEN ? PEN_SOUND_PEN : PEN_SOUND_ERASER);
            DrawCanvas_PlotBrush(canvas, Input_GetTouchX(), Input_GetTouchY());
        } else if (canvas->pen.down) {
            if (DrawCanvas_IsInDrawArea(Input_GetTouchX(), Input_GetTouchY())) {
                PenSound_Update(Math_Distance(canvas->lastX, canvas->lastY, Input_GetTouchX(), Input_GetTouchY()));
            } else {
                PenSound_Update(Math_Distance(0, 0, 0, 0));
            }

            y1 = Input_GetTouchY();
            x1 = Input_GetTouchX();
            y0 = canvas->lastY;
            x0 = canvas->lastX;

            if (DrawCanvas_AbsDiff(x0, x1) > DrawCanvas_AbsDiff(y0, y1)) {
                /* mostly horizontal: one point per x */
                if (x0 > x1) {
                    temp = x0; x0 = x1; x1 = temp;
                    temp = y0; y0 = y1; y1 = temp;
                    forwardX = FALSE;
                } else {
                    forwardX = TRUE;
                }
                dx = x1 - x0;
                slopeX = ((y1 - y0) << 12) / dx;
                if (forwardX == TRUE) {
                    for (stepX = 0, accX = 0; stepX <= dx; stepX++, accX += slopeX) {
                        DrawCanvas_PlotBrush(canvas, x0 + stepX, y0 + (accX >> 12));
                    }
                } else {
                    for (accX = 0; dx >= 0; dx--, accX += slopeX) {
                        DrawCanvas_PlotBrush(canvas, x0 + dx, y1 - (accX >> 12));
                    }
                }
            } else {
                /* mostly vertical: one point per y */
                if (y0 > y1) {
                    temp = x0; x0 = x1; x1 = temp;
                    temp = y0; y0 = y1; y1 = temp;
                    forwardY = FALSE;
                } else {
                    forwardY = TRUE;
                }
                dy = y1 - y0;
                slopeY = ((x1 - x0) << 12) / dy;
                if (forwardY == TRUE) {
                    for (stepY = 0, accY = 0; stepY <= dy; stepY++, accY += slopeY) {
                        DrawCanvas_PlotBrush(canvas, x0 + (accY >> 12), y0 + stepY);
                    }
                } else {
                    for (accY = 0; dy >= 0; dy--, accY += slopeY) {
                        DrawCanvas_PlotBrush(canvas, x1 - (accY >> 12), y0 + dy);
                    }
                }
            }
        }

        canvas->lastX = Input_GetTouchX();
        canvas->lastY = Input_GetTouchY();
        canvas->wasTouching = Input_IsTouching();
    } else if (canvas->wasTouching) {
        canvas->pen.down = FALSE;
        PenSound_Stop();
    }
}
