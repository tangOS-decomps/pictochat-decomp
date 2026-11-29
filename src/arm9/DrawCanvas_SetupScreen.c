// decomp: module=unk_autoload_0 addr=0x02327b54 name=DrawCanvas_SetupScreen
#include "include/draw_canvas.h"
#include "include/keyboard.h"

#pragma thumb on
#pragma optimize_for_size on

#define KEYBOARD_X 0x16
#define KEYBOARD_Y 0x60
#define KEYBOARD_BG_PALETTE 10
#define CANVAS_BG_FILL 0x7009
#define BG_SCREEN_SIZE 0x800

extern DrawCanvas G_023a0098;
extern u16 G_023a070c[BG_SCREEN_SIZE / 2];
extern u8 G_02343b64[];
extern u8 G_02343d44[];
extern u8 G_023486e4[];
extern u8 G_023488e4[];
extern u8 G_0233b4ac[];

void DrawCanvas_Init(DrawCanvas *canvas);
void DrawCanvas_InitScreenMap(void);
void DrawCanvas_UploadDisplay(DrawCanvas *canvas);
void DrawCanvas_DropChar(DrawCanvas *canvas, u16 ch, int x, int y);
void FUN_02323510(int x, int y, int unk);
void FUN_02336ce8(const void *src, u32 offset, u32 size);
void FUN_02336b0c(const void *src, u32 offset, u32 size);
void FUN_02336d2c(const void *src, u32 offset, u32 size);
void FUN_02336800(const void *src, u32 offset, u32 size);
void *FUN_0233665c(void);
void FUN_0233740c(u16 value, void *dest, u32 size);

void DrawCanvas_SetupScreen(void)
{
    DrawCanvas_Init(&G_023a0098);
    DrawCanvas_InitScreenMap();
    DrawCanvas_UploadDisplay(&G_023a0098);

    FUN_02323510(KEYBOARD_X, KEYBOARD_Y, 0);
    Keyboard_SetCallback((KeyboardCallback)DrawCanvas_DropChar, &G_023a0098);
    FUN_02336ce8(Keyboard_GetObjCharData(), 0, Keyboard_GetObjCharDataSize());
    Keyboard_BuildScreenMap(G_023a070c, KEYBOARD_BG_PALETTE, 0);
    FUN_02336b0c(G_023a070c, 0, BG_SCREEN_SIZE);

    FUN_02336d2c(G_02343b64, 0, G_02343d44 - G_02343b64);
    FUN_0233740c(CANVAS_BG_FILL, FUN_0233665c(), BG_SCREEN_SIZE);
    FUN_02336800(G_023486e4, 0, G_023488e4 - G_023486e4);
    FUN_02336800(G_0233b4ac, 0, 2);
}
