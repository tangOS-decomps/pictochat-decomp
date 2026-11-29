// decomp: module=unk_autoload_0 addr=0x02327bfc name=DrawCanvas_Send
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

#define SOUND_SEND 3
#define SOUND_NOTHING_TO_DO 0xf
#define CANVAS_BAND_SHIFT 11

BOOL Comm_CanSend(void);
int Owner_GetFavoriteColor(void);
u16 *Owner_LoadNickname(void);
void FUN_0232679c(u8 *image, int size, int color, u16 *nickname);
void ChatLog_JumpToHead(void);
void Comm_SendDrawing(u8 *image, int size);

void DrawCanvas_Send(DrawCanvas *canvas)
{
    int bandCount;
    u8 *image;
    int size;

    image = DrawCanvas_FindUsedBands((u8 *)canvas->unk_3c, &bandCount, TRUE);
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
