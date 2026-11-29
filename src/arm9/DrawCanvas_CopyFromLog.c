// decomp: module=unk_autoload_0 addr=0x02327c54 name=DrawCanvas_CopyFromLog
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

#define SOUND_COPY 5
#define SOUND_NOTHING_TO_DO 0xf

BOOL ChatLog_OverlayScrolledImage(u8 *dest);

void DrawCanvas_CopyFromLog(DrawCanvas *canvas)
{
    if (ChatLog_OverlayScrolledImage((u8 *)canvas->layers[0].pixels)) {
        Sound_PlaySeq(SOUND_COPY);
    } else {
        Sound_PlaySeq(SOUND_NOTHING_TO_DO);
    }
}
