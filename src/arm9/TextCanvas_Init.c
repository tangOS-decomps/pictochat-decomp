// decomp: module=unk_autoload_0 addr=0x02321600 name=TextCanvas_Init
#pragma optimize_for_size on
#include "include/text_canvas.h"
#include "include/string_table.h"
#include "include/owner_info.h"
#include "include/nitro/mi/memory.h"

void TextCanvas_Init(TextCanvas *canvas, u32 charVramOffset)
{
    u16 charBase;

    NNS_FndInitList(&canvas->sprites, 0);
    StringTable_SetLanguage(USER_INFO_FLAGS->language);
    charBase = charVramOffset >> 7;
    canvas->charBase = charBase;
    canvas->charBase2 = charBase;
    MIi_CpuClearFast(0, canvas->pixels, TEXT_CANVAS_BUFFER_SIZE);
}
