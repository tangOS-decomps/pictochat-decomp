// decomp: module=unk_autoload_0 addr=0x02330c4c name=OSi_RescheduleThread
#include "include/os_thread.h"
#include "include/nitro/os/context.h"
#include "include/nitro/os/thread.h"
#include "include/nitro/os/system.h"

// Switches to the highest-priority ready thread, or flags the switch for
// later when called from an interrupt.
void OSi_RescheduleThread(void)
{
    if (OSi_RescheduleCount == 0) {
        OSThreadInfo *info = &OSi_ThreadInfo;

        if (OSi_ThreadInfo.irqDepth != 0 || ARMProcessorMode() == OS_PROCMODE_IRQ) {
            info->isNeedRescheduling = TRUE;
        } else {
            OSThread *currentThread = *OSi_CurrentThreadPtr;
            OSThread *nextThread = OS_SelectThread();

            if (currentThread == nextThread || nextThread == NULL)
                return;

            if (currentThread->state != OS_THREAD_STATE_TERMINATED && OS_SaveContext(&currentThread->context))
                return;

            if (OSi_SystemCallbackInSwitchThread)
                OSi_SystemCallbackInSwitchThread(currentThread, nextThread);
            if (info->switchCallback)
                info->switchCallback(currentThread, nextThread);

            OSi_ThreadInfo.current = nextThread;
            OS_LoadContext(&nextThread->context);
        }
    }
}
