// decomp: module=arm7 addr=0x022c4e28 name=OSi_RescheduleThread
// flags: -O4,s -noThumb
#include "include/nitro/os/context.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/thread.h"

// Scheduler reschedule point. Bails out while OSi_RescheduleCount is held;
// inside an IRQ (irqDepth set, or OS_GetProcMode() == OS_PROCMODE_IRQ) it only
// latches isNeedRescheduling and leaves. Otherwise it picks the next runnable
// thread, and if that differs from the current one and the current one is
// either terminated or successfully saved by OS_SaveContext, runs the two
// switch hooks (system, then user), makes `next` current and resumes it via
// OS_LoadContext.
//
// OSi_ThreadInfo is reached twice: through the os_thread.c block for the
// irqDepth read and the final store, and through its own symbol (G_03804f84)
// for the flag and the user hook; that second pool word is in the ROM.
//
// NOTE: verify with --size 0xd4, not 0xcc - the stated bound excludes this
// function's own two trailing pool words.

void OSi_RescheduleThread(void)
{
    OSThreadInfo *info;
    OSThread *next;
    OSThread *cur;
    OSSwitchThreadCallback hook;

    if (OSi_RescheduleCount != 0) {
        return;
    }

    info = &G_03804f84;
    if (OSi_ThreadInfo.irqDepth != 0 || OS_GetProcMode() == OS_PROCMODE_IRQ) {
        info->isNeedRescheduling = TRUE;
        return;
    }

    cur = *OSi_CurrentThreadPtr;
    next = OSi_SelectThread();
    if (cur == next || next == NULL) {
        return;
    }

    if (cur->state != OS_THREAD_STATE_TERMINATED) {
        if (OS_SaveContext(&cur->context) != 0) {
            return;
        }
    }

    hook = OSi_SystemCallbackInSwitchThread;
    if (hook != NULL) {
        hook(cur, next);
    }
    hook = info->switchCallback;
    if (hook != NULL) {
        hook(cur, next);
    }

    OSi_ThreadInfo.current = next;
    OS_LoadContext(&next->context);
}
