// decomp: module=unk_autoload_0 addr=0x02332274 name=OSi_TerminateAfterExitHook
#include "include/nds/types.h"
#include "include/nitro/os/system.h"
#ifndef NULL
#define NULL 0
#endif

typedef void (*OSExitHook)(void *arg);

typedef struct OSExitHookInfo {
    OSExitHook func;
    void *arg;
} OSExitHookInfo;

extern OSExitHookInfo G_023c0b2c;

void OSi_TerminateAfterExitHook(void)
{
    OSExitHook hook = G_023c0b2c.func;
    if (hook != NULL) {
        G_023c0b2c.func = NULL;
        hook(G_023c0b2c.arg);
    }
    OS_Terminate();
}
