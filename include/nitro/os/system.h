#ifndef NITRO_OS_SYSTEM_H
#define NITRO_OS_SYSTEM_H

// NitroSDK os/system: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/pxi_fifo.h"
#include "include/os_thread.h"

#ifdef __cplusplus
extern "C" {
#endif

// How the program was started (OS_GetBootType).
enum {
    OS_BOOTTYPE_ILLEGAL = 0,
    OS_BOOTTYPE_ROM = 1,
    OS_BOOTTYPE_DOWNLOAD_MB = 2,
    OS_BOOTTYPE_NAND = 3,
    OS_BOOTTYPE_MEMORY = 4
};

// Boot information the launcher leaves in main RAM (HW_WM_BOOT_BUF).
typedef struct OSBootInfo {
    u16 bootType;
} OSBootInfo;

const OSBootInfo * OS_GetBootInfo(void);
u16 OS_GetBootType(void);
void OS_GetMacAddress(u8 *macAddress);
u32 OS_GetProcMode(void);
void OS_Halt(void);
void OS_Init(void);
void OS_InitReset(void);
int OS_IsRunOnDebugger(void);
void OS_SpinWaitCpuCycles(u32 count);
void OS_SpinWaitSysCycles(u32 cycles);
void OS_Terminate(void);
void OSi_CommonCallback(PXIFifoTag tag, u32 data, BOOL err);
void OSi_ReleaseResourcesOwnedBy(u32 mask, u16 owner);
void OSi_TerminateAfterExitHook(void);
int OSi_UpdateVFrame(int v);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_SYSTEM_H
