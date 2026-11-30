// flags: -O4,p
#include "include/name_tag_cache.h"
#include "include/nitro/mi/memory.h"
#include "include/text_sprite.h"
#include "include/msl_string.h"

#pragma push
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
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

void NameTagCache_ClearSeen(void)
{
    int i;

    for (i = 0; i < NAME_TAG_CACHE_SIZE; i++) {
        G_0239f15c[i].seen = FALSE;
    }
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

TextSprite *NameTagCache_Get(const u16 *name)
{
    NameTag *tag;
    int i;

    for (i = 0; i < NAME_TAG_CACHE_SIZE; i++) {
        if (wcsncmp(G_0239f15c[i].name, name, NAME_TAG_NAME_LENGTH) == 0) {
            tag = &G_0239f15c[i];
            goto found;
        }
    }

    /* not cached: take a free slot, or the first one when all are used */
    for (i = 0; i < NAME_TAG_CACHE_SIZE; i++) {
        tag = &G_0239f15c[i];
        if (!tag->used) {
            goto fill;
        }
    }
    tag = &G_0239f15c[0];

fill:
    MIi_CpuCopyFast(name, tag, sizeof(tag->name));
    TextSprite_SetText(&tag->sprite, tag->name);
    tag->used = TRUE;

found:
    tag->seen = TRUE;
    return &tag->sprite;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

void NameTagCache_Purge(void)
{
    int i;

    for (i = 0; i < NAME_TAG_CACHE_SIZE; i++) {
        if (G_0239f15c[i].used && !G_0239f15c[i].seen) {
            MIi_CpuClearFast(0, G_0239f15c[i].name, sizeof(G_0239f15c[i].name));
            G_0239f15c[i].used = FALSE;
        }
    }
}
#pragma pop
