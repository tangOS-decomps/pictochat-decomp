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
void GXS_LoadBG2Char(const void *src, u32 offset, u32 size);
void GXS_LoadBG2Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG3Char(const void *src, u32 offset, u32 size);
void GXS_LoadBGPltt(const void *src, u32 offset, u32 size);
void *G2S_GetBG3ScrPtr(void);
void MIi_CpuClear16(u16 value, void *dest, u32 size);

void DrawCanvas_SetupScreen(void)
{
    DrawCanvas_Init(&G_023a0098);
    DrawCanvas_InitScreenMap();
    DrawCanvas_UploadDisplay(&G_023a0098);

    FUN_02323510(KEYBOARD_X, KEYBOARD_Y, 0);
    Keyboard_SetCallback((KeyboardCallback)DrawCanvas_DropChar, &G_023a0098);
    GXS_LoadBG2Char(Keyboard_GetObjCharData(), 0, Keyboard_GetObjCharDataSize());
    Keyboard_BuildScreenMap(G_023a070c, KEYBOARD_BG_PALETTE, 0);
    GXS_LoadBG2Scr(G_023a070c, 0, BG_SCREEN_SIZE);

    GXS_LoadBG3Char(G_02343b64, 0, G_02343d44 - G_02343b64);
    MIi_CpuClear16(CANVAS_BG_FILL, G2S_GetBG3ScrPtr(), BG_SCREEN_SIZE);
    GXS_LoadBGPltt(G_023486e4, 0, G_023488e4 - G_023486e4);
    GXS_LoadBGPltt(G_0233b4ac, 0, 2);
}
