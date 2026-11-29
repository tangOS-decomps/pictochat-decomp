//cpp
// decomp: module=unk_autoload_0 addr=0x02331648 name=OS_InitArenaEx
#include "include/os_arena.h"

extern "C" void FUN_023318d4(int regionNo, u32 base, u32 sizeAndFlags);  // MPU region setup

// Opens the extended main RAM arena (empty on a 4MB console) and sets MPU
// region 1 over main RAM.
extern "C" void OS_InitArenaEx(void)
{
    (void)OS_GetConsoleType();

    OS_SetArenaHi(OS_ARENA_MAINEX, OS_GetInitArenaHi(OS_ARENA_MAINEX));
    OS_SetArenaLo(OS_ARENA_MAINEX, OS_GetInitArenaLo(OS_ARENA_MAINEX));

    FUN_023318d4(1, 0x02000000, 0x2a);
}
