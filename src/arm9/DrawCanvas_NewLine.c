// decomp: module=unk_autoload_0 addr=0x02325960 name=DrawCanvas_NewLine
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

#define TEXT_LAST_LINE_TOP 0x3d

BOOL DrawCanvas_NewLine(DrawCanvas *canvas)
{
    u16 line = canvas->currentLine;

    if (line == TEXT_LINE_COUNT - 1) {
        return FALSE;
    }
    if (canvas->textTop + line * TEXT_LINE_HEIGHT > TEXT_LAST_LINE_TOP) {
        return FALSE;
    }
    canvas->currentLine = line + 1;
    return TRUE;
}
