#ifndef OS_CONSOLE_H
#define OS_CONSOLE_H

// NitroSDK os_emulator.c: what kind of machine the program runs on.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OS_CONSOLE_NITRO        0x80000000
#define OS_CONSOLE_ISDEBUGGER   0x10000000
#define OS_CONSOLE_SIZE_4MB     0x00000001
#define OSi_CONSOLE_NOT_DETECT  0xffffffff

// File-local data of os_emulator.c, addressed from its start.
typedef struct OSConsoleStatics {
    u32 unk_00;
    u32 consoleTypeCache;   // 0x04: OSi_CONSOLE_NOT_DETECT until first asked
} OSConsoleStatics;

extern OSConsoleStatics G_02369e00;
#define OSi_ConsoleTypeCache G_02369e00.consoleTypeCache

// Device type bits, indexed by what OS_GetBootType reports.
extern u32 G_0233a140[];

u32 OS_GetBootType(void);

u32 OS_GetConsoleType(void);
u32 OSi_DetectDeviceType(void);
int OS_IsRunOnDebugger(void);

#ifdef __cplusplus
}
#endif

#endif // OS_CONSOLE_H
