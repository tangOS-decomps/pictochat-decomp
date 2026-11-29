#ifndef DRAW_CANVAS_H
#define DRAW_CANVAS_H

#include "include/game_common.h"
#include "include/input.h"
#include "include/message_table.h"
#include "include/tiled_bitmap.h"
#include "include/kana.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Pen tool kinds stored in DrawPen.tool. */
enum {
    PEN_TOOL_PEN = 2,
    PEN_TOOL_ERASER = 3
};

/* Brush shapes stored in DrawPen.shape. */
enum {
    PEN_SHAPE_DOT = 0,
    PEN_SHAPE_SQUARE = 1
};

/* Rainbow colour patterns stored in DrawCanvas.rainbowMode. */
enum {
    RAINBOW_OFF = 0,
    RAINBOW_CYCLE = 1,
    RAINBOW_MODE_2 = 2,     /* not handled by the brush */
    RAINBOW_BY_X = 3,
    RAINBOW_BY_Y = 4
};

#define RAINBOW_FIRST_COLOR 3
#define RAINBOW_COLOR_COUNT 13
#define RAINBOW_FRAMES_PER_COLOR 6

typedef struct {
    u16 shape : 4;
    u16 tool : 4;
    u16 down : 1;
    u16 unk_9 : 7;
} DrawPen;

/* Target for glyph drawing, set up by FontCanvas_Init. */
typedef struct {
    TiledBitmap bitmap;
    u16 unk_8;
    u16 unk_a;
    Font *fonts;
} GlyphTarget;

#define TEXT_LINE_COUNT 5
#define TEXT_LINE_CHARS 0x80
#define TEXT_LINE_HEIGHT 16
#define TEXT_LINE_INDENT 3

/* One line of text typed into the drawing; x is where the next glyph goes. */
typedef struct {
    u16 chars[TEXT_LINE_CHARS];
    u16 length;
    u16 x;
} TextLine;

typedef struct {
    GlyphTarget target;
    u16 *pixels;            /* 0x10: CANVAS_BUFFER_SIZE bytes, 4bpp tiled */
} CanvasLayer;

typedef struct {
    CanvasLayer layers[3];  /* 0x00 */
    u16 *unk_3c;
    u16 *displayPixels;     /* 0x40: copy uploaded to OBJ VRAM */
    u32 bufferSize;         /* 0x44 */
    DrawPen pen;            /* 0x48 */
    u16 unk_4a;
    u16 lastX;              /* 0x4c */
    u16 lastY;              /* 0x4e */
    u16 wasTouching;        /* 0x50 */
    u16 unk_52;
    u16 unk_54;
    TextLine lines[TEXT_LINE_COUNT]; /* 0x56 */
    u16 currentLine;        /* 0x56a */
    u16 textTop;            /* 0x56c: y of the first text line in the text layer */
    u16 outsideFrames;      /* 0x56e: frames the pen has been held outside the draw area */
    u8 rainbowMode;         /* 0x570 */
    u8 rainbowCounter;      /* 0x571 */
    u8 unk_572[2];
} DrawCanvas;

#define CANVAS_BUFFER_SIZE 0x2800
#define CANVAS_WIDTH_PX 0x100
#define CANVAS_HEIGHT_PX 0x50

/* Drawing area on the touch screen, in screen pixels. */
#define DRAW_AREA_LEFT 0x18
#define DRAW_AREA_RIGHT 0xfc
#define DRAW_AREA_TOP 0x12
#define DRAW_AREA_BOTTOM 0x62
#define NAME_TAG_HEIGHT 0x10

/* Special key codes from the keyboard. */
enum {
    KEY_CODE_SMALL_KANA = 7,
    KEY_CODE_BACKSPACE = 8,
    KEY_CODE_DAKUTEN = 9,
    KEY_CODE_NEWLINE = 10,
    KEY_CODE_HANDAKUTEN = 11
};

#define PEN_SOUND_PEN 0xd
#define PEN_SOUND_ERASER 0xe

u16 Input_IsTouching(void);
TouchState Input_GetTouchState(void);
u16 Input_GetTouchX(void);
u16 Input_GetTouchY(void);

void PenSound_Start(int sound);
void PenSound_Stop(void);
void PenSound_Update(int distance);
int DrawCanvas_IsInDrawArea(int x, int y);
int DrawCanvas_AbsDiff(int a, int b);
int Math_Distance(int x0, int y0, int x1, int y1);
Font *Font_GetCanvasFont(void);
void FontCanvas_Init(GlyphTarget *target, u16 *pixels, u16 width, u16 height, int unk, Font *fonts);
void MIi_CpuClearFast(u32 value, void *dest, u32 size);
void MI_CpuFill8(void *dest, u8 value, u32 size);
void DC_FlushRange(void *start, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size);
int NameTag_GetWidth(void);
void DrawCanvas_ResetText(DrawCanvas *canvas, int firstLineX, int top);
u32 Font_GetCharAdvance(Font *font, u16 ch);
u32 Font_GetCharLeft(Font *font, u16 ch);
void Font_DrawChar(Font *font, GlyphTarget *target, int x, int y, u16 ch, int color);
s32 Keyboard_GetPage(void);
void TiledBitmap_FillRect(TiledBitmap *bitmap, int left, int top, int right, int bottom, u8 color);
u16 DrawCanvas_GetLastChar(DrawCanvas *canvas);
BOOL DrawCanvas_NewLine(DrawCanvas *canvas);
void DrawCanvas_TypeChar(DrawCanvas *canvas, u16 ch);
BOOL DrawCanvas_IsBlank(const u32 *buffer, int size);
void DrawCanvas_OverlayPixels(u8 *dest, const u8 *src, int size);
void FUN_02325834(DrawCanvas *canvas, BOOL backUpALine);
void FUN_0232529c(u16 *pixels, int x, int y, int color);
void DrawCanvas_PlotBrush(DrawCanvas *canvas, int x, int y);
int DrawCanvas_GetCycleColor(DrawCanvas *canvas);
void DrawCanvas_Clear(DrawCanvas *canvas);
u8 *DrawCanvas_FindUsedBands(u8 *pixels, int *bandCount, BOOL skipNameTag);
void Sound_PlaySeq(int seq);

#ifdef __cplusplus
}
#endif

#endif
