// decomp: module=unk_autoload_0 addr=0x023273fc name=NameTagCache_Get
#include "include/name_tag_cache.h"
#include "include/nitro/mi/memory.h"
#include "include/msl_string.h"
#include "include/text_sprite.h"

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
