// decomp: module=unk_autoload_0 addr=0x0232a4c8 name=CommLink_NextRandom
#include "include/comm_state.h"

#pragma thumb on

#define RAND_MULTIPLIER 0x5eedf715
#define RAND_INCREMENT  0x1b0cb173

u32 CommLink_NextRandom(void)
{
    return G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
}
