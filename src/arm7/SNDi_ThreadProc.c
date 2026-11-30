// decomp: module=arm7 addr=0x022c7be0 name=SNDi_ThreadProc
// flags: -O4,s
#include "include/nitro/snd/snd.h"
#include "include/os_tick.h"
#include "include/snd_main_arm7.h"
#include "include/os_wram_arm7.h"

// Sound thread body: sets up the driver and a periodic alarm, then services one
// message at a time (1 = periodic tick, 2 = wakeup) forever.

#pragma thumb on

extern void FUN_022c9c48(void);
extern void FUN_022c86b4(int doPeriodicProc);
extern void FUN_022c7e7c(int doPeriodicProc);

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
