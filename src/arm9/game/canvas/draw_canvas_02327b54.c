// flags: -O4,p
#include "include/chat_scene.h"
#include "include/draw_canvas.h"
#include "include/keyboard.h"
#include "include/nitro/gx/g2.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/memory.h"
#include "include/comm_state.h"
#include "include/owner_info.h"

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define KEYBOARD_X 0x16
#define KEYBOARD_Y 0x60
#define KEYBOARD_BG_PALETTE 10
#define CANVAS_BG_FILL 0x7009
#define BG_SCREEN_SIZE 0x800

extern u16 G_023a070c[BG_SCREEN_SIZE / 2];
extern u8 G_02343b64[];
extern u8 G_02343d44[];
extern u8 G_0233b4ac[];

void DrawCanvas_Init(DrawCanvas *canvas);
void DrawCanvas_InitScreenMap(void);
void DrawCanvas_DropChar(DrawCanvas *canvas, u16 ch, int x, int y);
void FUN_02323510(int x, int y, int unk);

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
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define SOUND_SEND 3
#define SOUND_NOTHING_TO_DO 0xf
#define CANVAS_BAND_SHIFT 11

void FUN_0232679c(u8 *image, int size, int color, u16 *nickname);
void ChatLog_JumpToHead(void);

void DrawCanvas_Send(DrawCanvas *canvas)
{
    int bandCount;
    u8 *image;
    int size;

    image = DrawCanvas_FindUsedBands((u8 *)canvas->merged, &bandCount, TRUE);
    if (Comm_CanSend() && image != NULL) {
        size = bandCount << CANVAS_BAND_SHIFT;
        FUN_0232679c(image, size, Owner_GetFavoriteColor(), Owner_LoadNickname());
        ChatLog_JumpToHead();
        Comm_SendDrawing(image, size);
        DrawCanvas_Clear(canvas);
        Sound_PlaySeq(SOUND_SEND);
    } else {
        Sound_PlaySeq(SOUND_NOTHING_TO_DO);
    }
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define SOUND_COPY 5

BOOL ChatLog_OverlayScrolledImage(u8 *dest);

void DrawCanvas_CopyFromLog(DrawCanvas *canvas)
{
    if (ChatLog_OverlayScrolledImage((u8 *)canvas->layers[0].pixels)) {
        Sound_PlaySeq(SOUND_COPY);
    } else {
        Sound_PlaySeq(SOUND_NOTHING_TO_DO);
    }
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define SOUND_CLEAR 4

void DrawCanvas_ClearWithSound(DrawCanvas *canvas)
{
    int bandCount;

    if (DrawCanvas_FindUsedBands((u8 *)canvas->merged, &bandCount, TRUE)) {
        Sound_PlaySeq(SOUND_CLEAR);
    } else {
        Sound_PlaySeq(SOUND_NOTHING_TO_DO);
    }
    DrawCanvas_Clear(canvas);
}
#pragma pop
