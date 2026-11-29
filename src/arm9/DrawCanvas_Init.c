// decomp: module=unk_autoload_0 addr=0x02325654 name=DrawCanvas_Init
#include "include/draw_canvas.h"
#include "include/font_access.h"
#include "include/game_heap.h"
#include "include/nitro/mi/memory.h"

#pragma thumb on
#pragma optimize_for_size on

void DrawCanvas_Clear(DrawCanvas *canvas);

void DrawCanvas_Init(DrawCanvas *canvas)
{
    MI_CpuFill8(canvas, 0, sizeof(DrawCanvas));

    canvas->layers[0].pixels = Heap_Alloc(CANVAS_BUFFER_SIZE);
    canvas->layers[1].pixels = Heap_Alloc(CANVAS_BUFFER_SIZE);
    canvas->layers[2].pixels = Heap_Alloc(CANVAS_BUFFER_SIZE);
    FontCanvas_Init(&canvas->layers[0].target, canvas->layers[0].pixels, CANVAS_WIDTH_PX, CANVAS_HEIGHT_PX, 0, Font_GetCanvasFont());
    FontCanvas_Init(&canvas->layers[1].target, canvas->layers[1].pixels, CANVAS_WIDTH_PX, CANVAS_HEIGHT_PX, 0, Font_GetCanvasFont());
    FontCanvas_Init(&canvas->layers[2].target, canvas->layers[2].pixels, CANVAS_WIDTH_PX, CANVAS_HEIGHT_PX, 0, Font_GetCanvasFont());
    canvas->unk_3c = Heap_Alloc(CANVAS_BUFFER_SIZE);
    canvas->displayPixels = Heap_Alloc(CANVAS_BUFFER_SIZE);
    canvas->bufferSize = CANVAS_BUFFER_SIZE;

    canvas->pen.shape = PEN_SHAPE_SQUARE;
    canvas->pen.tool = PEN_TOOL_PEN;
    DrawCanvas_Clear(canvas);
}
