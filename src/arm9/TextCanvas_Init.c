// decomp: module=unk_autoload_0 addr=0x02321600 name=TextCanvas_Init
#pragma optimize_for_size on
#include "include/text_canvas.h"

typedef struct {
    u16 language : 3;
    u16 unk_3 : 13;
} UserConfig;

#define USER_CONFIG ((UserConfig *)0x02FFFCE4)

extern void MIi_CpuClearFast(u32 value, void *dest, u32 size);
extern void NNS_FndInitList(TextCanvas *canvas, int);
extern void StringTable_SetLanguage(int language);

void TextCanvas_Init(TextCanvas *canvas, u32 charVramOffset)
{
    u16 charBase;

    NNS_FndInitList(canvas, 0);
    StringTable_SetLanguage(USER_CONFIG->language);
    charBase = charVramOffset >> 7;
    canvas->charBase = charBase;
    canvas->charBase2 = charBase;
    MIi_CpuClearFast(0, canvas->pixels, TEXT_CANVAS_BUFFER_SIZE);
}
