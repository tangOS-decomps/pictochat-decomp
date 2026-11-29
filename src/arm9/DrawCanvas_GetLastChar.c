// decomp: module=unk_autoload_0 addr=0x02325cb4 name=DrawCanvas_GetLastChar
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

u16 DrawCanvas_GetLastChar(DrawCanvas *canvas)
{
    if (canvas->lines[canvas->currentLine].length == 0) {
        return 0;
    }
    return canvas->lines[canvas->currentLine].chars[canvas->lines[canvas->currentLine].length - 1];
}
