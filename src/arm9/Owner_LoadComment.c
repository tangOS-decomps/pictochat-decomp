// decomp: module=unk_autoload_0 addr=0x02322844 name=Owner_LoadComment
#pragma optimize_for_size on
#include "include/owner_info.h"

extern u16 G_0238e1fa[OWNER_COMMENT_MAX + 1];
extern void MIi_CpuCopy16(const void *src, void *dest, u32 size);

u16 *Owner_LoadComment(void)
{
    OwnerComment *comment = OWNER_COMMENT;

    MIi_CpuCopy16(comment->text, G_0238e1fa, comment->length * sizeof(u16));
    G_0238e1fa[comment->length] = 0;
    return G_0238e1fa;
}
