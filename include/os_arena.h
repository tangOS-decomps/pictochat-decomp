#ifndef OS_ARENA_H
#define OS_ARENA_H

// NitroSDK os_arena.c: the free memory ranges ("arenas") left after the
// program image, one per memory region.

#include "include/nds/types.h"
#include "include/os_irq.h"   // G_03000000, the DTCM base (SDK_AUTOLOAD_DTCM_START)

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NULL
#define NULL 0
#endif

typedef enum {
    OS_ARENA_MAIN = 0,
    OS_ARENA_MAIN_SUBPRIV = 1,
    OS_ARENA_MAINEX = 2,
    OS_ARENA_ITCM = 3,
    OS_ARENA_DTCM = 4,
    OS_ARENA_SHARED = 5,
    OS_ARENA_WRAM_MAIN = 6,
    OS_ARENA_WRAM_SUB = 7,          // shared WRAM given to the ARM7
    OS_ARENA_WRAM_SUBPRIV = 8,      // ARM7 private WRAM
    OS_ARENA_MAX = 9
} OSArenaId;

// Shared with the ARM7: lo[OS_ARENA_MAX] then hi[OS_ARENA_MAX].
typedef struct OSArenaInfo {
    void *lo[OS_ARENA_MAX];     // 0x02fffda0
    void *hi[OS_ARENA_MAX];     // 0x02fffdc4
} OSArenaInfo;

#define OSi_ArenaInfo (*(OSArenaInfo *)0x02fffda0)

// File-local data of os_arena.c, addressed from its start.
typedef struct OSArenaStatics {
    u32 initialized;            // 0x00
    u32 mainExArenaEnabled;     // 0x04
} OSArenaStatics;

extern OSArenaStatics G_023c0a38;
#define OSi_ArenaInitialized G_023c0a38.initialized
#define OSi_MainExArenaEnabled G_023c0a38.mainExArenaEnabled

// Linker-defined bounds with no symbols.txt rows; they go by their linked
// values.
extern char G_020010a0[];   // SDK_MAIN_ARENA_LO
extern char G_023e0000[];   // SDK_SECTION_ARENA_EX_START
extern char G_01ff8280[];   // SDK_SECTION_ARENA_ITCM_START
extern char G_03000080[];   // SDK_SECTION_ARENA_DTCM_START
extern char G_00001000[];   // SDK_IRQ_STACKSIZE
extern char G_00000000[];   // SDK_SYS_STACKSIZE

#ifdef SDK_ARM7
// ARM7 linker-defined bounds. The stack sizes go by name (their addresses
// are the values); the arena starts go by their linked addresses.
extern char SDK_SYS_STACKSIZE[];
extern char SDK_IRQ_STACKSIZE[];
extern char G_0231966c[];   // SDK_MAIN_ARENA_LO: main memory free for the ARM7
extern char G_03807258[];   // SDK_SUBPRIV_ARENA_LO: end of the ARM7 private WRAM image
#endif

#define HW_MAIN_MEM_MAIN_END 0x023e0000
#define HW_MAIN_MEM_EX_END 0x02700000
#define HW_ITCM_END 0x02000000
#define HW_SHARED_ARENA_LO 0x02fff000
#define HW_SHARED_ARENA_HI 0x02fff680
#define HW_WRAM 0x037f8000
#define HW_MAIN_MEM_SUBPRIV_END 0x027ff000
#define HW_PRV_WRAM 0x03800000
#define HW_PRV_WRAM_IRQ_STACK_END 0x0380ff80

#define OS_CONSOLE_SIZE_MASK 0x0000000f
#define OS_CONSOLE_SIZE_4MB 0x00000001
u32 OS_GetConsoleType(void);

void OS_SetArenaHi(OSArenaId id, void *newHi);
void OS_SetArenaLo(OSArenaId id, void *newLo);

#ifdef __cplusplus
}
#endif

#endif // OS_ARENA_H
