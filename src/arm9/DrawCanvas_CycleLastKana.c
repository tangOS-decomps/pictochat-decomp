// decomp: module=unk_autoload_0 addr=0x02325804 name=DrawCanvas_CycleLastKana
#include "include/draw_canvas.h"
#include "include/keyboard.h"

#pragma thumb on
#pragma optimize_for_size on


void DrawCanvas_CycleLastKana(DrawCanvas *canvas)
{
    u16 last = DrawCanvas_GetLastChar(canvas);

    if (Keyboard_GetPage() == KEYBOARD_PAGE_1 && last != 0) {
        FUN_02325834(canvas, FALSE);
        DrawCanvas_TypeChar(canvas, Kana_CycleVariant(last));
    }
}
