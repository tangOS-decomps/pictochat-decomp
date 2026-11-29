// decomp: module=unk_autoload_0 addr=0x02325a54 name=DrawCanvas_HandleKey
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on


void DrawCanvas_HandleKey(DrawCanvas *canvas, int key)
{
    u16 last;
    u16 ch;

    if (key <= 0) {
        return;
    }

    switch (key) {
    case KEY_CODE_NEWLINE:
        DrawCanvas_NewLine(canvas);
        return;
    case KEY_CODE_BACKSPACE:
        FUN_02325834(canvas, TRUE);
        return;
    case KEY_CODE_SMALL_KANA:
        last = DrawCanvas_GetLastChar(canvas);
        if (last == 0) {
            return;
        }
        ch = Kana_ToggleSmall(last);
        if (ch == last) {
            return;
        }
        FUN_02325834(canvas, FALSE);
        DrawCanvas_TypeChar(canvas, ch);
        return;
    case KEY_CODE_DAKUTEN:
        last = DrawCanvas_GetLastChar(canvas);
        if (last == 0) {
            return;
        }
        ch = FUN_02323e60(last);
        if (ch == last) {
            return;
        }
        FUN_02325834(canvas, FALSE);
        DrawCanvas_TypeChar(canvas, ch);
        return;
    case KEY_CODE_HANDAKUTEN:
        last = DrawCanvas_GetLastChar(canvas);
        if (last == 0) {
            return;
        }
        ch = Kana_ToggleHandakuten(last);
        if (ch == last) {
            return;
        }
        FUN_02325834(canvas, FALSE);
        DrawCanvas_TypeChar(canvas, ch);
        return;
    default:
        DrawCanvas_TypeChar(canvas, key);
        return;
    }
}
