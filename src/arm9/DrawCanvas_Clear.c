// decomp: module=unk_autoload_0 addr=0x0232571c name=DrawCanvas_Clear
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

void DrawCanvas_Clear(DrawCanvas *canvas)
{
    FUN_0233746c(0, canvas->layers[0].pixels, canvas->bufferSize);
    FUN_0233746c(0, canvas->unk_3c, canvas->bufferSize);
    FUN_0233746c(0, canvas->displayPixels, canvas->bufferSize);
    FUN_0233746c(0, canvas->layers[2].pixels, canvas->bufferSize);
    DrawCanvas_ResetText(canvas, NameTag_GetWidth() + 5, 1);
}
