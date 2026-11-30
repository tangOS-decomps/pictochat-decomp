// decomp: module=unk_autoload_0 addr=0x02327c70 name=DrawCanvas_ClearWithSound
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

#define SOUND_CLEAR 4
#define SOUND_NOTHING_TO_DO 0xf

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
