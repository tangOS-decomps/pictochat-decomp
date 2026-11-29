#ifndef DRAW_CANVAS_H
#define DRAW_CANVAS_H

#include "include/game_common.h"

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

typedef struct {
    u8 unk_0[0x10];
    u16 *pixels;            /* 0x10: 4bpp tiled canvas */
    u8 unk_14[0x34];
    DrawPen pen;            /* 0x48 */
    u16 unk_4a;
    u16 lastX;              /* 0x4c */
    u16 lastY;              /* 0x4e */
    u8 unk_50[0x520];
    u8 rainbowMode;         /* 0x570 */
    u8 rainbowCounter;      /* 0x571 */
} DrawCanvas;

void FUN_0232529c(u16 *pixels, int x, int y, int color);
void DrawCanvas_PlotBrush(DrawCanvas *canvas, int x, int y);
int DrawCanvas_GetCycleColor(DrawCanvas *canvas);

#endif
