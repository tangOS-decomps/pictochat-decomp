// flags: -O4,s
#include "include/nitro/snd/snd.h"
#include "include/snd_main_arm7.h"
#include "include/os_wram_arm7.h"
#include "include/os_tick.h"

#pragma push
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
#pragma pop

#pragma push
// Arms the sound alarm to first fire 0x10000 ticks from now and then repeat
// every 0xaa8 ticks, with a null user argument. FUN_022c7298 / FUN_022c72a4
// are the Thumb->ARM veneers to OS_GetTick and OS_SetPeriodicAlarm. The
// handler pool word is the odd Thumb address 0x037ff65d (SNDi_AlarmCallback
// at its run address), spelled as a literal here so the pool reproduces
// exactly rather than going through a relocation.
// NOTE: verify with --size 0x40, not funcs.json's 0x32 - the stated size
// excludes the 2-byte alignment nop and the three trailing pool words.

#pragma thumb on

void SND_StartIntervalTimer(void)
{
    FUN_022c72a4(&SNDi_Alarm, FUN_022c7298() + 0x10000, 0xaa8,
                 (OSAlarmHandler)0x037ff65d, 0);
}
#pragma pop

#pragma push
#pragma thumb on

void SND_StopIntervalTimer(void)
{
    FUN_037fe090(&SNDi_Alarm);
}
#pragma pop

#pragma push
#pragma thumb on

void SND_SendWakeupMessage(void)
{
    (void)FUN_037fd140(&SNDi_MesgQueue, (OSMessage)SND_MESSAGE_WAKEUP_THREAD, 0);
}
#pragma pop

void SNDi_LockMutex(void)
{
}

void SNDi_UnlockMutex(void)
{
}

#pragma push
// Interval alarm handler: posts the periodic message to the sound thread.

#pragma thumb on

void SNDi_AlarmCallback(void *arg)
{
    (void)FUN_037fd140(&SNDi_MesgQueue, (OSMessage)SND_MESSAGE_PERIODIC, 0);
}
#pragma pop

#pragma push
// Sound thread body: sets up the driver and a periodic alarm, then services one
// message at a time (1 = periodic tick, 2 = wakeup) forever.

#pragma thumb on

void SNDi_ThreadProc(void *arg)
{
    FUN_022c7c8c(&SNDi_MesgQueue, SNDi_MesgBuffer, 8);
    FUN_022c728c(&SNDi_Alarm);
    SND_ExChannelInit();
    SND_SeqInit();
    SND_AlarmInit();
    SND_Enable();
    SND_SetOutputSelector(0, 0, 0, 0);
    SND_SetMasterVolume(0x7f);
    FUN_022c72a4(&SNDi_Alarm, FUN_022c7298() + 0x10000, 0xaa8, FUN_037ff65c, 0);

    while (1) {
        OSMessage message;
        int doPeriodicProc = 0;

        (void)FUN_022c7c98(&SNDi_MesgQueue, &message, 1);
        switch ((int)message) {
        case SND_MESSAGE_PERIODIC:
            doPeriodicProc = 1;
            break;
        case SND_MESSAGE_WAKEUP_THREAD:
            break;
        }
        SND_UpdateExChannel();
        FUN_022c9c48();
        FUN_022c86b4(doPeriodicProc);
        FUN_022c7e7c(doPeriodicProc);
        SND_UpdateSharedWork();
        (void)SND_CalcRandom();
    }
}
#pragma pop
