// decomp: module=unk_autoload_0 addr=0x023273dc name=NameTagCache_ClearSeen
#include "include/name_tag_cache.h"

#pragma thumb on
#pragma optimize_for_size on

void NameTagCache_ClearSeen(void)
{
    int i;

    for (i = 0; i < NAME_TAG_CACHE_SIZE; i++) {
        G_0239f15c[i].seen = FALSE;
    }
}
