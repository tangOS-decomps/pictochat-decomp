// flags: -O4,p
#include "include/draw_canvas.h"
#include "include/nitro/os/cache.h"
#include "include/font_access.h"
#include "include/game_heap.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/gx/gx_load.h"
#include "include/keyboard.h"

#pragma push
#pragma thumb on
#pragma optimize_for_size on

void ColorCycle_EmptyHook(void);

void DrawCanvas_PlotBrush(DrawCanvas *canvas, int x, int y)
{
    int color;
    int size;
    int half;
    int col;
    int row;

    color = 0;
    size = 1;
    switch (canvas->pen.tool) {
    case PEN_TOOL_ERASER:
        size = 4;
        break;
    case PEN_TOOL_PEN:
        color = size;
        size = 2;
        switch (canvas->rainbowMode) {
        case RAINBOW_OFF:
        case RAINBOW_MODE_2:
            break;
        case RAINBOW_BY_X:
            color = x % RAINBOW_COLOR_COUNT + RAINBOW_FIRST_COLOR;
            break;
        case RAINBOW_BY_Y:
            color = y % RAINBOW_COLOR_COUNT + RAINBOW_FIRST_COLOR;
            break;
        case RAINBOW_CYCLE:
            color = canvas->rainbowCounter / RAINBOW_FRAMES_PER_COLOR % RAINBOW_COLOR_COUNT + RAINBOW_FIRST_COLOR;
            ColorCycle_EmptyHook();
            break;
        }
        canvas->rainbowCounter++;
        break;
    }

    switch (canvas->pen.shape) {
    case PEN_SHAPE_DOT:
        FUN_0232529c(canvas->layers[0].pixels, x, y, color);
        break;
    case PEN_SHAPE_SQUARE:
        half = size / 2;
        for (row = 0; row < size; row++) {
            for (col = 0; col < size; col++) {
                FUN_0232529c(canvas->layers[0].pixels, x - half + col, y - half + row, color);
            }
        }
        break;
    }
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

int DrawCanvas_GetCycleColor(DrawCanvas *canvas)
{
    return canvas->rainbowCounter / RAINBOW_FRAMES_PER_COLOR % RAINBOW_COLOR_COUNT + RAINBOW_FIRST_COLOR;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

/*
 * Pen input for the drawing area: a new touch inside the canvas starts a stroke,
 * and while the pen stays down every frame draws a line from the last touch point
 * to the new one, stepping along the longer axis with a 20.12 fixed-point slope.
 */
void DrawCanvas_UpdatePen(DrawCanvas *canvas, int unused)
{
    int x1;
    int y1;
    int slopeY;
    int accY;
    int stepY;
    int slopeX;
    int accX;
    int stepX;
    BOOL forwardY;
    BOOL forwardX;
    int x0;
    int y0;
    int temp;
    int dx;
    int dy;

    if (Input_IsTouching()) {
        if (Input_GetTouchState() == TOUCH_STATE_PRESSED && DrawCanvas_IsInDrawArea(Input_GetTouchX(), Input_GetTouchY())) {
            canvas->pen.down = TRUE;
            PenSound_Start(canvas->pen.tool == PEN_TOOL_PEN ? PEN_SOUND_PEN : PEN_SOUND_ERASER);
            DrawCanvas_PlotBrush(canvas, Input_GetTouchX(), Input_GetTouchY());
        } else if (canvas->pen.down) {
            if (DrawCanvas_IsInDrawArea(Input_GetTouchX(), Input_GetTouchY())) {
                PenSound_Update(Math_Distance(canvas->lastX, canvas->lastY, Input_GetTouchX(), Input_GetTouchY()));
            } else {
                PenSound_Update(Math_Distance(0, 0, 0, 0));
            }

            y1 = Input_GetTouchY();
            x1 = Input_GetTouchX();
            y0 = canvas->lastY;
            x0 = canvas->lastX;

            if (DrawCanvas_AbsDiff(x0, x1) > DrawCanvas_AbsDiff(y0, y1)) {
                /* mostly horizontal: one point per x */
                if (x0 > x1) {
                    temp = x0; x0 = x1; x1 = temp;
                    temp = y0; y0 = y1; y1 = temp;
                    forwardX = FALSE;
                } else {
                    forwardX = TRUE;
                }
                dx = x1 - x0;
                slopeX = ((y1 - y0) << 12) / dx;
                if (forwardX == TRUE) {
                    for (stepX = 0, accX = 0; stepX <= dx; stepX++, accX += slopeX) {
                        DrawCanvas_PlotBrush(canvas, x0 + stepX, y0 + (accX >> 12));
                    }
                } else {
                    for (accX = 0; dx >= 0; dx--, accX += slopeX) {
                        DrawCanvas_PlotBrush(canvas, x0 + dx, y1 - (accX >> 12));
                    }
                }
            } else {
                /* mostly vertical: one point per y */
                if (y0 > y1) {
                    temp = x0; x0 = x1; x1 = temp;
                    temp = y0; y0 = y1; y1 = temp;
                    forwardY = FALSE;
                } else {
                    forwardY = TRUE;
                }
                dy = y1 - y0;
                slopeY = ((x1 - x0) << 12) / dy;
                if (forwardY == TRUE) {
                    for (stepY = 0, accY = 0; stepY <= dy; stepY++, accY += slopeY) {
                        DrawCanvas_PlotBrush(canvas, x0 + (accY >> 12), y0 + stepY);
                    }
                } else {
                    for (accY = 0; dy >= 0; dy--, accY += slopeY) {
                        DrawCanvas_PlotBrush(canvas, x1 - (accY >> 12), y0 + dy);
                    }
                }
            }
        }

        canvas->lastX = Input_GetTouchX();
        canvas->lastY = Input_GetTouchY();
        canvas->wasTouching = Input_IsTouching();
    } else if (canvas->wasTouching) {
        canvas->pen.down = FALSE;
        PenSound_Stop();
    }
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

void DrawCanvas_UploadDisplay(DrawCanvas *canvas)
{
    DC_StoreRange(canvas->displayPixels, canvas->bufferSize);
    GXS_LoadBG1Char(canvas->displayPixels, 0, canvas->bufferSize);
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

void DrawCanvas_Init(DrawCanvas *canvas)
{
    MI_CpuFill8(canvas, 0, sizeof(DrawCanvas));

    canvas->layers[0].pixels = Heap_Alloc(CANVAS_BUFFER_SIZE);
    canvas->layers[1].pixels = Heap_Alloc(CANVAS_BUFFER_SIZE);
    canvas->layers[2].pixels = Heap_Alloc(CANVAS_BUFFER_SIZE);
    FontCanvas_Init(&canvas->layers[0].target, canvas->layers[0].pixels, CANVAS_WIDTH_PX, CANVAS_HEIGHT_PX, 0, Font_GetCanvasFont());
    FontCanvas_Init(&canvas->layers[1].target, canvas->layers[1].pixels, CANVAS_WIDTH_PX, CANVAS_HEIGHT_PX, 0, Font_GetCanvasFont());
    FontCanvas_Init(&canvas->layers[2].target, canvas->layers[2].pixels, CANVAS_WIDTH_PX, CANVAS_HEIGHT_PX, 0, Font_GetCanvasFont());
    canvas->merged = Heap_Alloc(CANVAS_BUFFER_SIZE);
    canvas->displayPixels = Heap_Alloc(CANVAS_BUFFER_SIZE);
    canvas->bufferSize = CANVAS_BUFFER_SIZE;

    canvas->pen.shape = PEN_SHAPE_SQUARE;
    canvas->pen.tool = PEN_TOOL_PEN;
    DrawCanvas_Clear(canvas);
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

void DrawCanvas_Clear(DrawCanvas *canvas)
{
    MIi_CpuClearFast(0, canvas->layers[0].pixels, canvas->bufferSize);
    MIi_CpuClearFast(0, canvas->merged, canvas->bufferSize);
    MIi_CpuClearFast(0, canvas->displayPixels, canvas->bufferSize);
    MIi_CpuClearFast(0, canvas->layers[2].pixels, canvas->bufferSize);
    DrawCanvas_ResetText(canvas, NameTag_GetWidth() + 5, 1);
}
#pragma pop

#pragma push
#pragma thumb on
void SubScreen_ResetBgOffsets(void) {
    int *p = (int *)0x04001014;
    p[0] = 0x01EE0000;
    p[1] = 0x01A001EA;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define CANVAS_MAP_ROWS 10
#define CANVAS_MAP_COLUMNS 32

extern u16 G_0239c114[32][CANVAS_MAP_COLUMNS];

/* The canvas is a run of consecutive tiles, so its screen map is just 0, 1, 2, ... */
void DrawCanvas_InitScreenMap(void)
{
    int row;
    int col;

    for (row = 0; row < CANVAS_MAP_ROWS; row++) {
        for (col = 0; col < CANVAS_MAP_COLUMNS; col++) {
            G_0239c114[row][col] = col + row * CANVAS_MAP_COLUMNS;
        }
    }
    DC_StoreRange(G_0239c114, sizeof(G_0239c114));
    GXS_LoadBG1Scr(G_0239c114, 0, sizeof(G_0239c114));
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

/* Copies the non-zero 4bpp pixels of src over dest, leaving dest where src is transparent. */
void DrawCanvas_OverlayPixels(u8 *dest, const u8 *src, int size)
{
    int i;
    u8 *out;
    int low;
    int high;

    out = dest;
    for (i = 0; i < size; i++) {
        low = *src & 0x0F;
        if ((u8)low) {
            *out = (*out & 0xF0) + low;
        }
        high = *src & 0xF0;
        if ((u8)high) {
            *out = high + (*out & 0x0F);
        }
        out++;
        src++;
    }
    DC_FlushRange(dest, size);
}
#pragma pop

#pragma push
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
#pragma pop

#pragma push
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
#pragma pop

#pragma push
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
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define TEXT_RIGHT_EDGE 0xe1
#define TEXT_LAYER_LEFT 0x18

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
    Font_DrawChar(Font_GetCanvasFont(), &canvas->layers[1].target.canvas,
                 canvas->lines[line].x + TEXT_LAYER_LEFT - offset,
                 canvas->textTop + line * TEXT_LINE_HEIGHT, ch, 1);
    canvas->lines[canvas->currentLine].x += width + 1;
}
#pragma pop

#pragma push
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
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

/* Where a dropped letter may start a text block: the draw area minus room for one glyph. */
#define TEXT_AREA_RIGHT 0xee
#define TEXT_AREA_BOTTOM 0x54
#define SOUND_DROP_CHAR 0x19

/* Screen position of the text layer's origin. */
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
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define CANVAS_BAND_COUNT 5
#define CANVAS_BAND_SIZE 0x800      /* two rows of 32 tiles: 16 pixel lines */
#define CANVAS_TILE_ROW_SIZE 0x400

/*
 * Finds the bands of a 256x80 drawing that hold any pixels, so only those are sent.
 * Returns the first used band and stores how many follow in *bandCount, or NULL
 * when the drawing is empty. With skipNameTag the tiles under the name tag are
 * cleared first, and a band kept only for them is put back.
 */
u8 *DrawCanvas_FindUsedBands(u8 *pixels, int *bandCount, BOOL skipNameTag)
{
    int nameTagSize = ((NameTag_GetWidth() & ~7) + DRAW_AREA_LEFT) / 8 * 32;

    if (skipNameTag) {
        MIi_CpuClearFast(0, pixels, nameTagSize);
        MIi_CpuClearFast(0, pixels + CANVAS_TILE_ROW_SIZE, nameTagSize);
    }

    *bandCount = CANVAS_BAND_COUNT;
    while (DrawCanvas_IsBlank((u32 *)pixels, CANVAS_BAND_SIZE) && *bandCount != 0) {
        pixels += CANVAS_BAND_SIZE;
        (*bandCount)--;
    }
    if (*bandCount == 0) {
        return NULL;
    }

    if (*bandCount >= 1) {
        while (DrawCanvas_IsBlank((u32 *)(pixels + (*bandCount - 1) * CANVAS_BAND_SIZE), CANVAS_BAND_SIZE)) {
            (*bandCount)--;
        }
        if (skipNameTag) {
            if (!DrawCanvas_IsBlank((u32 *)pixels, nameTagSize) || !DrawCanvas_IsBlank((u32 *)(pixels + CANVAS_TILE_ROW_SIZE), nameTagSize)) {
                (*bandCount)++;
                pixels -= CANVAS_BAND_SIZE;
            }
        }
    }
    return pixels;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

BOOL DrawCanvas_IsBlank(const u32 *buffer, int size)
{
    size = (size + 3) >> 2;
    while (size-- != 0) {
        if (*buffer != 0) {
            return FALSE;
        }
        buffer++;
    }
    return TRUE;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

BOOL DrawCanvas_IsInDrawArea(int x, int y)
{
    if (x >= DRAW_AREA_LEFT && x < DRAW_AREA_RIGHT && y >= DRAW_AREA_TOP && y < DRAW_AREA_BOTTOM) {
        /* the sender's name tag covers the top-left corner */
        if (y < DRAW_AREA_TOP + NAME_TAG_HEIGHT && x < NameTag_GetWidth() + DRAW_AREA_LEFT) {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}
#pragma pop

// Contributed by opie-x (TangOS Discord): AI-assisted candidate (local
// checkpoints/final-v1 model), verified byte-exact via tools/match.py.
// Absolute difference.
int DrawCanvas_AbsDiff(int a, int b) {
    if (a > b) return a - b;
    return b - a;
}

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define REG_SQRTCNT (*(vu16 *)0x040002B0)
#define REG_SQRT_RESULT (*(vu32 *)0x040002B4)
#define REG_SQRT_PARAM (*(u32 *)0x040002B8)
#define SQRT_BUSY 0x8000

int Math_Distance(int x0, int y0, int x1, int y1)
{
    x0 = x1 - x0;
    y0 = y1 - y0;
    REG_SQRT_PARAM = x0 * x0 + y0 * y0;
    while (REG_SQRTCNT & SQRT_BUSY) {
    }
    return REG_SQRT_RESULT;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

u16 DrawCanvas_GetLastChar(DrawCanvas *canvas)
{
    if (canvas->lines[canvas->currentLine].length == 0) {
        return 0;
    }
    return canvas->lines[canvas->currentLine].chars[canvas->lines[canvas->currentLine].length - 1];
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define PEN_OUTSIDE_LIMIT 60

void DrawCanvas_UpdateOutsideTimer(DrawCanvas *canvas)
{
    if (!canvas->pen.down || DrawCanvas_IsInDrawArea(Input_GetTouchX(), Input_GetTouchY())) {
        canvas->outsideFrames = 0;
        return;
    }
    if (canvas->outsideFrames < PEN_OUTSIDE_LIMIT) {
        canvas->outsideFrames++;
        if (canvas->outsideFrames == PEN_OUTSIDE_LIMIT) {
            Input_Init();
        }
    }
}
#pragma pop
