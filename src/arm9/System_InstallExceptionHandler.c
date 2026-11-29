// decomp: module=unk_autoload_0 addr=0x02322d8c name=System_InstallExceptionHandler
#include "include/game_common.h"

#pragma optimize_for_size on

extern void FUN_02331a3c(void);
extern void FUN_02331a58(void (*handler)(u32 context, void *arg), void *arg);
extern void FUN_02331498(void);
extern void _ZN4CP1516DrainWriteBufferEv(void);

/* Empty handler that sits just before this function (0x02322d88). */
extern void FUN_02322d88(u32 context, void *arg);

void System_InstallExceptionHandler(void)
{
    FUN_02331a3c();
    FUN_02331a58(FUN_02322d88, NULL);
    FUN_02331498();
    _ZN4CP1516DrainWriteBufferEv();
}
