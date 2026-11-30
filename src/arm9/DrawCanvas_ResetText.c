// decomp: module=unk_autoload_0 addr=0x02325910 name=DrawCanvas_ResetText
#include "include/draw_canvas.h"
#include "include/nitro/mi/memory.h"

#pragma thumb on
#pragma optimize_for_size on

void DrawCanvas_ResetText(DrawCanvas *canvas, int firstLineX, int top)
{
    int i;

    MIi_CpuClearFast(0, canvas->lines, sizeof(canvas->lines));
    MIi_CpuClearFast(0, canvas->layers[1].pixels, canvas->bufferSize);
    canvas->lines[0].x = firstLineX;
    for (i = 1; i < TEXT_LINE_COUNT; i++) {
        canvas->lines[i].x = TEXT_LINE_INDENT;
    }
    canvas->currentLine = 0;
    canvas->textTop = top;
}
