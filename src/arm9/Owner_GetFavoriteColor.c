// decomp: module=unk_autoload_0 addr=0x02322870 name=Owner_GetFavoriteColor
#pragma optimize_for_size on
#include "include/game_common.h"

typedef struct {
    u8 favoriteColor : 4;
    u8 unk_4 : 4;
} OwnerColor;

#define OWNER_COLOR ((OwnerColor *)0x02FFFC82)
#define FAVORITE_COLOR_COUNT 16

int Owner_GetFavoriteColor(void)
{
    int color = OWNER_COLOR->favoriteColor;

    if (color >= FAVORITE_COLOR_COUNT) {
        color = 1;
    }
    return color;
}
