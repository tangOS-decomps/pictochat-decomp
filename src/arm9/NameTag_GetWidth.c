// decomp: module=unk_autoload_0 addr=0x02327990 name=NameTag_GetWidth
#include "include/game_common.h"

#pragma thumb on
#pragma optimize_for_size on

#define NAME_TAG_BASE_WIDTH 0x37

typedef struct {
    u8 unk_0[0xc];
    u16 nameWidth;      /* 0x0c: pixel width of the user's name */
} NameTagLayout;

extern NameTagLayout G_023a060c;

int NameTag_GetExtraWidth(int width, int scale);

int NameTag_GetWidth(void)
{
    return NameTag_GetExtraWidth(G_023a060c.nameWidth, 2) + NAME_TAG_BASE_WIDTH;
}
