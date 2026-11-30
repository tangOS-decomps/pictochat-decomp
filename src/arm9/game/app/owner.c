// flags: -O4,p
#include "include/owner_info.h"
#include "include/nitro/mi/memory.h"
#include "include/game_common.h"

#pragma push
#pragma optimize_for_size on

extern u16 G_0238e1e4[OWNER_NICKNAME_MAX + 1];

u16 *Owner_LoadNickname(void)
{
    OwnerNickname *nickname = OWNER_NICKNAME;

    MIi_CpuCopy16(nickname->text, G_0238e1e4, nickname->length * sizeof(u16));
    G_0238e1e4[nickname->length] = 0;
    return G_0238e1e4;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

extern u16 G_0238e1fa[OWNER_COMMENT_MAX + 1];

u16 *Owner_LoadComment(void)
{
    OwnerComment *comment = OWNER_COMMENT;

    MIi_CpuCopy16(comment->text, G_0238e1fa, comment->length * sizeof(u16));
    G_0238e1fa[comment->length] = 0;
    return G_0238e1fa;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define FAVORITE_COLOR_COUNT 16

int Owner_GetFavoriteColor(void)
{
    int color = USER_INFO->favoriteColor;

    if (color >= FAVORITE_COLOR_COUNT) {
        color = 1;
    }
    return color;
}
#pragma pop
