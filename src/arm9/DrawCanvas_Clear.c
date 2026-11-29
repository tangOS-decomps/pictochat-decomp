// decomp: module=unk_autoload_0 addr=0x0232571c name=DrawCanvas_Clear
#include "include/draw_canvas.h"
#include "include/nitro/mi/memory.h"

#pragma thumb on
#pragma optimize_for_size on

void DrawCanvas_Clear(DrawCanvas *canvas)
{
    MIi_CpuClearFast(0, canvas->layers[0].pixels, canvas->bufferSize);
    MIi_CpuClearFast(0, canvas->unk_3c, canvas->bufferSize);
    MIi_CpuClearFast(0, canvas->displayPixels, canvas->bufferSize);
    MIi_CpuClearFast(0, canvas->layers[2].pixels, canvas->bufferSize);
    DrawCanvas_ResetText(canvas, NameTag_GetWidth() + 5, 1);
}
