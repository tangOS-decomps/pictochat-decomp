// decomp: module=unk_autoload_0 addr=0x02327bfc name=DrawCanvas_Send
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

#define SOUND_SEND 3
#define SOUND_NOTHING_TO_DO 0xf
#define CANVAS_BAND_SHIFT 11

BOOL FUN_02329228(void);
int Owner_GetFavoriteColor(void);
u16 *Owner_LoadNickname(void);
void FUN_0232679c(u8 *image, int size, int color, u16 *nickname);
void FUN_02327390(void);
void FUN_02329144(u8 *image, int size);

void DrawCanvas_Send(DrawCanvas *canvas)
{
    int bandCount;
    u8 *image;
    int size;

    image = DrawCanvas_FindUsedBands((u8 *)canvas->unk_3c, &bandCount, TRUE);
    if (FUN_02329228() && image != NULL) {
        size = bandCount << CANVAS_BAND_SHIFT;
        FUN_0232679c(image, size, Owner_GetFavoriteColor(), Owner_LoadNickname());
        FUN_02327390();
        FUN_02329144(image, size);
        DrawCanvas_Clear(canvas);
        Sound_PlaySeq(SOUND_SEND);
    } else {
        Sound_PlaySeq(SOUND_NOTHING_TO_DO);
    }
}
