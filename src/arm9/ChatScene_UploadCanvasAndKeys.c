// decomp: module=unk_autoload_0 addr=0x02328ce4 name=ChatScene_UploadCanvasAndKeys
#include "include/nitro/gx/gx_load.h"
#include "include/chat_scene.h"
#include "include/draw_canvas.h"
#include "include/keyboard.h"

void ChatScene_UploadCanvasAndKeys(void)
{
    DrawCanvas_UploadDisplay(&G_023a0098);
    GXS_LoadBG2Char(Keyboard_GetObjCharData(), 0, Keyboard_GetObjCharDataSize());
}
