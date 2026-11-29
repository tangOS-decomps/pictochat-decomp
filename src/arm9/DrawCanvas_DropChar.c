// decomp: module=unk_autoload_0 addr=0x02325b00 name=DrawCanvas_DropChar
#include "include/draw_canvas.h"
#include "include/font_access.h"

#pragma thumb on
#pragma optimize_for_size on

/* Where a dropped letter may start a text block: the draw area minus room for one glyph. */
#define TEXT_AREA_RIGHT 0xee
#define TEXT_AREA_BOTTOM 0x54
#define SOUND_DROP_CHAR 0x19

/* Screen position of the text layer's origin. */
#define TEXT_LAYER_LEFT 0x18
#define TEXT_LAYER_TOP 0x10

static inline BOOL IsInTextArea(int x, int y)
{
    if (x >= DRAW_AREA_LEFT && x < TEXT_AREA_RIGHT && y >= DRAW_AREA_TOP && y < TEXT_AREA_BOTTOM) {
        if (y < DRAW_AREA_TOP + NAME_TAG_HEIGHT && x < NameTag_GetWidth() + DRAW_AREA_LEFT) {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

/*
 * A key dragged off the keyboard and dropped on the canvas: the text typed so far
 * is stamped into the drawing and a new text block starts under the drop point.
 */
void DrawCanvas_DropChar(DrawCanvas *canvas, u16 ch, int x, int y)
{
    int left;
    int top;

    left = x - (int)Font_GetCharAdvance(Font_GetCanvasFont(), ch) / 2 - 1;
    top = y - 8;
    if (IsInTextArea(left, top)) {
        DrawCanvas_OverlayPixels((u8 *)canvas->layers[0].pixels, (u8 *)canvas->layers[1].pixels, canvas->bufferSize);
        DrawCanvas_ResetText(canvas, left - TEXT_LAYER_LEFT, top - TEXT_LAYER_TOP);
        DrawCanvas_TypeChar(canvas, ch);
        Sound_PlaySeq(SOUND_DROP_CHAR);
    }
}
