// flags: -O4,p
#include "include/nds/types.h"
#include "include/nitro/os/ownerInfo.h"
#include "include/nitro/math/math.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"

#define OS_RESOURCE_COUNT 9

// Which of the nine shared resources are taken, and the owner ID of each.
typedef struct OSResourceTable {
    u32 usedMask;
    u16 owner[OS_RESOURCE_COUNT];
} OSResourceTable;

extern u32 G_023c0b14;
extern u16 G_023c0b18[OS_RESOURCE_COUNT];

void OSi_InitResourceOwners(void)
{
    int i;

    G_023c0b14 = 0;
    for (i = 0; i < OS_RESOURCE_COUNT; i++)
        G_023c0b18[i] = 0;
}

// Frees every resource in mask that is held by owner.
void OSi_ReleaseResourcesOwnedBy(u32 mask, u16 owner)
{
    u32 enabled = OS_DisableInterrupts();
    u32 pending = mask & G_023c0b14 & 0x1ff;

    for (;;) {
        int bit = 31 - MATH_CountLeadingZerosFunc(pending);
        u32 keep;
        if (bit < 0)
            break;
        keep = ~(1 << bit);
        pending &= keep;
        if (owner == G_023c0b18[bit]) {
            G_023c0b18[bit] = 0;
            G_023c0b14 &= keep;
        }
    }
    OS_RestoreInterrupts(enabled);
}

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

#pragma push
// Runs OS_DisableInterrupts once and then halts the CPU forever - this never
// returns, which is why there is no epilogue after the loop.

#pragma thumb on
void OS_Terminate(void)
{
    OS_DisableInterrupts();
    for (;;) OS_Halt();
}
#pragma pop

#pragma push
#pragma thumb off
asm void OS_Halt(void){
    mov r0, #0
    mcr p15, 0, r0, c7, c0, 4
    bx lr
}
#pragma pop
