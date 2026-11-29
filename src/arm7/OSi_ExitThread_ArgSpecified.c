// decomp: module=arm7 addr=0x022c5164 name=OSi_ExitThread_ArgSpecified
// flags: -O4,s -noThumb

// With a destructor stack set up, restarts the thread on that stack inside OSi_ExitThread
// (irqs masked in the saved cpsr). Without one it calls OSi_ExitThread directly.

#include "include/os_thread_arm7.h"

extern void OS_InitContext(void *context, unsigned long newpc, unsigned long newsp);
extern void OS_LoadContext(void *ctx);
extern void OSi_ExitThread(void *arg);
extern void FUN_037fcc54(void *arg);

void OSi_ExitThread_ArgSpecified(OSThread *thread, void *arg)
{
    if (G_03804f68.unk14 != 0) {
        OS_InitContext(&thread->context, (unsigned long)FUN_037fcc54, G_03804f68.unk14);
        thread->context.r[0] = (unsigned int)arg;
        thread->context.cpsr |= 0x80;
        thread->state = OS_THREAD_STATE_READY;
        OS_LoadContext(&thread->context);
    } else {
        OSi_ExitThread(arg);
    }
}
