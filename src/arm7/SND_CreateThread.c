// decomp: module=arm7 addr=0x022c7b18 name=SND_CreateThread
// flags: -O4,s
#include "include/nitro/snd/snd.h"
#include "include/snd_main_arm7.h"
#include "include/os_wram_arm7.h"

// One-shot startup of the sound thread: guarded by SNDi_ThreadCreated, it
// initialises the command queue and then creates and wakes the thread that
// runs on the 1 KiB sound stack, at the caller-supplied priority. The thread
// procedure (SndThread) is passed by its WRAM run address.

#pragma thumb on

void SND_CreateThread(u32 prio)
{
    if (SNDi_ThreadCreated == 0) {
        SNDi_ThreadCreated = 1;
        SND_CommandInit();
        FUN_022c09e0(&SNDi_Thread, (void (*)(void *))0x037ff671, NULL,
                     SNDi_ThreadStack + SND_THREAD_STACK_SIZE / sizeof(u64),
                     SND_THREAD_STACK_SIZE, prio);
        FUN_022c0a20(&SNDi_Thread);
    }
}
