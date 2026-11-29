//cpp
// decomp: module=unk_autoload_0 addr=0x0232563c name=DrawCanvas_UploadDisplay
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

namespace CP15 { void FlushDataCache(u32 start, u32 size); }

extern "C" void DrawCanvas_UploadDisplay(DrawCanvas *canvas)
{
    CP15::FlushDataCache((u32)canvas->displayPixels, canvas->bufferSize);
    GXS_LoadBG1Char(canvas->displayPixels, 0, canvas->bufferSize);
}
