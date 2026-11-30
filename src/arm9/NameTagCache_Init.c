// decomp: module=unk_autoload_0 addr=0x023273a0 name=NameTagCache_Init
#include "include/name_tag_cache.h"
#include "include/nitro/mi/memory.h"
#include "include/text_sprite.h"

#pragma thumb on
#pragma optimize_for_size on

void NameTagCache_Init(void)
{
    int i;

    MIi_CpuClearFast(0, G_0239f15c, sizeof(G_0239f15c));
    for (i = 0; i < NAME_TAG_CACHE_SIZE; i++) {
        TextSprite_Create(TextCanvas_GetMain(), &G_0239f15c[i].sprite, G_0233b99c, 1);
    }
}
