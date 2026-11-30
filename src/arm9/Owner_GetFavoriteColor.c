#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/owner_info.h"

#define FAVORITE_COLOR_COUNT 16

int Owner_GetFavoriteColor(void)
{
    int color = USER_INFO->favoriteColor;

    if (color >= FAVORITE_COLOR_COUNT) {
        color = 1;
    }
    return color;
}
