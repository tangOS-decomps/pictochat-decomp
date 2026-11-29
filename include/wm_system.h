#ifndef WM_SYSTEM_H
#define WM_SYSTEM_H

// NitroSDK wm_system.c: the library's file-local state and the plumbing that
// carries commands to the ARM7. The WM work area itself (WMArm9Buf, WMStatus,
// the error and state codes) is modelled once, in wm_work.h.

#include "include/nds/types.h"
#include "include/msl_printf.h"  // va_list
#include "include/os_message.h"
#include "include/pm.h"
#include "include/pxi_fifo.h"
#include "include/wm_work.h"

#ifdef __cplusplus
extern "C" {
#endif

#define WM_APIFIFO_BUF_SIZE 0x100

// wm_system.c's statics, reached through one base address (0x023bd8a0).
typedef struct WMSystemState {
    u16 initialized;                    // 0x00: wmInitialized
    u16 pad_2;
    WMArm9Buf *wm9buf;                  // 0x04: the work area handed to WM_Init
    PMGenCallbackInfo exitCallbackInfo; // 0x08: runs WMi_OnExit, see WMi_RegisterExitCallback
} WMSystemState;

extern WMSystemState G_023bd8a0;
// G_023bd8a0.exitCallbackInfo under its own symbol, as the PM calls address it.
extern PMGenCallbackInfo G_023bd8a8;
// Free ARM7 command buffers (WM_APIFIFO_BUF_SIZE bytes each); see WmGetCommandBuffer4Arm7.
extern OSMessageQueue G_023bd8b8;

// mwcc's stdarg for ARM: arguments sit in 4-byte stack slots after the last named one.
#define va_start(ap, last) ((ap) = (char *)(((u32)&(last) & ~3) + 4))
#define va_arg(ap, type) (*(type *)(((ap) += 4) - 4))
#define va_end(ap) ((void)0)

u16 *WmGetCommandBuffer4Arm7(void);
void WmClearFifoRecvFlag(void);
void FUN_0232c570(int tag, u32 data, BOOL err);  // WmReceiveFifo: the PXI tag 10 handler

#ifdef __cplusplus
}
#endif

#endif // WM_SYSTEM_H
