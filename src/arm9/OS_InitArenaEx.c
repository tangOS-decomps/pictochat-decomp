// decomp: module=unk_autoload_0 addr=0x02331648 name=OS_InitArenaEx
#include "include/os_arena.h"
#include "include/os_protection_region.h"
#include "include/nitro/os/arena.h"
#include "include/nitro/os/protectionRegion.h"
#include "include/nitro/os/system.h"

#define HW_MAIN_MEM 0x02000000
#define HW_C6_PR_4MB 0x2a

// Opens the extended main RAM arena (empty on a 4MB console) and sets MPU
// region 1 over main RAM.
void OS_InitArenaEx(void)
{
    (void)OS_GetConsoleType();

    OS_SetArenaHi(OS_ARENA_MAINEX, OS_GetInitArenaHi(OS_ARENA_MAINEX));
    OS_SetArenaLo(OS_ARENA_MAINEX, OS_GetInitArenaLo(OS_ARENA_MAINEX));

    OS_SetProtectionRegionEx(1, HW_MAIN_MEM, HW_C6_PR_4MB);
}
