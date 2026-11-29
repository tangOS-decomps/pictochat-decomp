// decomp: module=unk_autoload_0 addr=0x0232598c name=DrawCanvas_TypeChar
#include "include/draw_canvas.h"
#include "include/font_access.h"

#pragma thumb on
#pragma optimize_for_size on

#define TEXT_RIGHT_EDGE 0xe1
#define TEXT_LAYER_LEFT 0x18

BOOL DrawCanvas_NewLine(DrawCanvas *canvas);

void DrawCanvas_TypeChar(DrawCanvas *canvas, u16 ch)
{
    u16 width;
    u16 offset;
    u16 length;
    u16 line;

    width = Font_GetCharAdvance(Font_GetCanvasFont(), ch);
    offset = Font_GetCharLeft(Font_GetCanvasFont(), ch);

    if (width + canvas->lines[canvas->currentLine].x > TEXT_RIGHT_EDGE && !DrawCanvas_NewLine(canvas)) {
        return;
    }

    length = canvas->lines[canvas->currentLine].length++;
    canvas->lines[canvas->currentLine].chars[length] = ch;

    line = canvas->currentLine;
    Font_DrawChar(Font_GetCanvasFont(), &canvas->layers[1].target,
                 canvas->lines[line].x + TEXT_LAYER_LEFT - offset,
                 canvas->textTop + line * TEXT_LINE_HEIGHT, ch, 1);
    canvas->lines[canvas->currentLine].x += width + 1;
}
