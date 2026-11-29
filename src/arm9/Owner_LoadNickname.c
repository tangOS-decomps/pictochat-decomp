// decomp: module=unk_autoload_0 addr=0x02322820 name=Owner_LoadNickname
#pragma optimize_for_size on
#include "include/owner_info.h"

extern u16 G_0238e1e4[OWNER_NICKNAME_MAX + 1];
extern void MIi_CpuCopy16(const void *src, void *dest, u32 size);

u16 *Owner_LoadNickname(void)
{
    OwnerNickname *nickname = OWNER_NICKNAME;

    MIi_CpuCopy16(nickname->text, G_0238e1e4, nickname->length * sizeof(u16));
    G_0238e1e4[nickname->length] = 0;
    return G_0238e1e4;
}
