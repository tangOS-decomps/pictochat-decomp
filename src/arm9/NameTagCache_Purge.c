// decomp: module=unk_autoload_0 addr=0x02327474 name=NameTagCache_Purge
#include "include/name_tag_cache.h"
#include "include/nitro/mi/memory.h"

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
