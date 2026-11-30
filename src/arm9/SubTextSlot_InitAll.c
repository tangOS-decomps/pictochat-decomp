// decomp: module=unk_autoload_0 addr=0x023274b4 name=SubTextSlot_InitAll
#include "include/name_tag_cache.h"
#include "include/nitro/mi/memory.h"
#include "include/text_sprite.h"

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
