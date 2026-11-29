// decomp: module=unk_autoload_0 addr=0x02328ce4 name=ChatScene_UploadCanvasAndKeys
#include "include/nitro/gx/gx_load.h"

    extern void DrawCanvas_UploadDisplay(void *p);
    extern int Keyboard_GetObjCharData(void);
    extern int Keyboard_GetObjCharDataSize(void);

    void ChatScene_UploadCanvasAndKeys(void) {
        DrawCanvas_UploadDisplay((void *)0x023a0098);
        int t1 = Keyboard_GetObjCharData();
        int t2 = Keyboard_GetObjCharDataSize();
        GXS_LoadBG2Char(t1, 0, t2);
    }
