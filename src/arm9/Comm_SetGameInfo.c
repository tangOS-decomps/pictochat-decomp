// decomp: module=unk_autoload_0 addr=0x0232a51c name=Comm_SetGameInfo
#include "include/comm_state.h"

#pragma thumb on

#define RAND_MULTIPLIER 0x5eedf715
#define RAND_INCREMENT  0x1b0cb173
#define COMM_TAG_KEEP   0xe34d

void FUN_02337584(const void *src, void *dest, u32 size);
u8 CommChannels_GetRoom(void);

void Comm_SetGameInfo(u16 tag, u8 unk_5)
{
    CommGameInfo info;

    if (tag == COMM_TAG_KEEP) {
        FUN_02337584(G_023bd698.buf_34, &info, sizeof(info));
    } else {
        info.tag = tag;
    }
    G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
    info.unk_2 = G_023bd698.randSeed;
    info.room = CommChannels_GetRoom();
    info.unk_5 = unk_5;
    info.version = COMM_GAME_INFO_VERSION;
    FUN_02337584(&info, G_023bd698.buf_34, sizeof(info));
}
