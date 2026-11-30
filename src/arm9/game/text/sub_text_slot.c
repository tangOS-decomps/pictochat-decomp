// flags: -O4,p
#include "include/name_tag_cache.h"
#include "include/nitro/mi/memory.h"
#include "include/text_sprite.h"
#include "include/oam_buffer.h"
#include "include/sprite_anim.h"

#pragma push
#pragma thumb on
#pragma optimize_for_size on

void SubTextSlot_InitAll(void)
{
    int i;

    MIi_CpuClearFast(0, G_0239f4f8, sizeof(G_0239f4f8));
    G_0239f4f4 = 0;
    for (i = 0; i < SUB_TEXT_SLOT_COUNT; i++) {
        TextSprite_Create(TextCanvas_GetSub(), &G_0239f4f8[i].sprite, G_0233b904, 1);
    }
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define FRAME_CELL_EVEN     0x18
#define FRAME_CELL_ODD      0x19
#define FRAME_CELL_MIDDLE   0x16
#define FRAME_CELL_BOTTOM   0x17
#define FRAME_PALETTE_BASE  8

void SubTextSlot_DrawAll(void)
{
    int i;
    u16 color;
    int frame;
    int width;
    int rows;
    BOOL shortTail;
    int j;

    for (i = 0; i < (int)G_0239f4f4; i++) {
        if (G_0239f4f8[i].sprite.width != 0) {
            FUN_023210c8(&G_0239f4f8[i].sprite, G_0239f4f8[i].y - 1, 0, 0, 0);
        }
        color = G_0239f4f8[i].colorIndex;
        if ((int)color % 2) {
            frame = FRAME_CELL_ODD;
        } else {
            frame = FRAME_CELL_EVEN;
        }
        OamBuffer_AddSpriteAtWithPalette(Oam_GetSubBuffer(), G_0235ed70, &G_0233b5cc, frame,
                                         G_0239f4f8[i].y, 0, (u32)color / 2 + FRAME_PALETTE_BASE);

        width = G_0239f4f8[i].sprite.width;
        rows = ((width + 2) & ~7) / 8;
        if (((width + 7) & ~7) - rows * 8 < 4) {
            shortTail = TRUE;
        } else {
            shortTail = FALSE;
        }
        for (j = 0; j < rows + 1; j++) {
            OamBuffer_AddSpriteAtWithPalette(Oam_GetSubBuffer(), G_0235ed70, &G_0233b5cc, FRAME_CELL_MIDDLE,
                                             G_0239f4f8[i].y + j * 8, 0, 0);
        }
        OamBuffer_AddSpriteAtWithPalette(Oam_GetSubBuffer(), G_0235ed70, &G_0233b5cc, FRAME_CELL_BOTTOM,
                                         G_0239f4f8[i].y + j * 8 - shortTail * 8 / 2, 0, 0);
    }
}
#pragma pop
