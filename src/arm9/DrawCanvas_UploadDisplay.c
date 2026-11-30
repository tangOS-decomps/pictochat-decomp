// decomp: module=unk_autoload_0 addr=0x0232563c name=DrawCanvas_UploadDisplay
#include "include/draw_canvas.h"
#include "include/nitro/os/cache.h"

#pragma thumb on
#pragma optimize_for_size on

void DrawCanvas_UploadDisplay(DrawCanvas *canvas)
{
    DC_StoreRange(canvas->displayPixels, canvas->bufferSize);
    GXS_LoadBG1Char(canvas->displayPixels, 0, canvas->bufferSize);
}
