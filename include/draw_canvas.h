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

/* Target for glyph drawing, set up by FUN_0232db10. */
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
    u16 unk_56e;
    u8 rainbowMode;         /* 0x570 */
    u8 rainbowCounter;      /* 0x571 */
    u8 unk_572[2];
} DrawCanvas;

#define CANVAS_BUFFER_SIZE 0x2800
#define CANVAS_WIDTH_PX 0x100
#define CANVAS_HEIGHT_PX 0x50

#define PEN_SOUND_PEN 0xd
#define PEN_SOUND_ERASER 0xe

u16 Input_IsTouching(void);
TouchState Input_GetTouchState(void);
u16 Input_GetTouchX(void);
u16 Input_GetTouchY(void);

void FUN_023278ac(int sound);
void FUN_023278e0(void);
void FUN_023278f0(int distance);
int FUN_02325c4c(int x, int y);
int FUN_02325c7c(int a, int b);
int FUN_02325c88(int x0, int y0, int x1, int y1);
Font *FUN_02321c60(void);
void FUN_0232db10(GlyphTarget *target, u16 *pixels, u16 width, u16 height, int unk, Font *fonts);
void FUN_0233746c(u32 value, void *dest, u32 size);
void FUN_023374f0(void *dest, u8 value, u32 size);
void FUN_02331504(void *start, u32 size);
void FUN_02336c60(const void *src, u32 offset, u32 size);
void FUN_02336a84(const void *src, u32 offset, u32 size);
int FUN_02327990(void);
void DrawCanvas_ResetText(DrawCanvas *canvas, int line, int unk);
u32 FUN_0232de60(Font *font, u16 ch);
u32 FUN_0232df14(Font *font, u16 ch);
void FUN_0232dc5c(Font *font, GlyphTarget *target, int x, int y, u16 ch, int color);
s32 Keyboard_GetPage(void);
void TiledBitmap_FillRect(TiledBitmap *bitmap, int left, int top, int right, int bottom, u8 color);
void FUN_0232529c(u16 *pixels, int x, int y, int color);
void DrawCanvas_PlotBrush(DrawCanvas *canvas, int x, int y);
int DrawCanvas_GetCycleColor(DrawCanvas *canvas);

#ifdef __cplusplus
}
#endif

#endif
