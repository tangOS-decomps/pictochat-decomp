// decomp: module=arm7 addr=0x022c7be0 name=SNDi_ThreadProc
// flags: -O4,s

// Sound thread body: sets up the driver and a periodic alarm, then services one
// message at a time (1 = periodic tick, 2 = wakeup) forever.

#pragma thumb on

typedef unsigned long long OSTick;

extern unsigned char G_03805324[];
extern void *G_03805304[8];
extern unsigned char G_03805344[];

extern void FUN_022c7c8c(void *mq, void **msgArray, int msgCount);   /* veneer to OS_InitMessageQueue */
extern int FUN_022c7c98(void *mq, void **msg, int flags);   /* veneer to OS_ReceiveMessage */
extern void FUN_022c728c(void *alarm);   /* veneer to OS_CreateAlarm */
extern OSTick FUN_022c7298(void);   /* veneer to OS_GetTick */
extern void FUN_022c72a4(void *alarm, OSTick start, OSTick period, void (*handler)(void *), void *arg);   /* veneer to OS_SetPeriodicAlarm */
extern void FUN_037ff65c(void *arg);   /* SNDi_AlarmCallback (WRAM) */

extern void SND_ExChannelInit(void);
extern void SND_SeqInit(void);
extern void SND_AlarmInit(void);
extern void SND_Enable(void);
extern void SND_SetOutputSelector(int left, int right, int channel1, int channel3);
extern void SND_SetMasterVolume(int volume);
extern void SND_UpdateExChannel(void);
extern void FUN_022c9c48(void);
extern void FUN_022c86b4(int doPeriodicProc);
extern void FUN_022c7e7c(int doPeriodicProc);
extern void SND_UpdateSharedWork(void);
extern unsigned short SND_CalcRandom(void);

void SNDi_ThreadProc(void *arg)
{
    FUN_022c7c8c(G_03805324, G_03805304, 8);
    FUN_022c728c(G_03805344);
    SND_ExChannelInit();
    SND_SeqInit();
    SND_AlarmInit();
    SND_Enable();
    SND_SetOutputSelector(0, 0, 0, 0);
    SND_SetMasterVolume(0x7f);
    FUN_022c72a4(G_03805344, FUN_022c7298() + 0x10000, 0xaa8, FUN_037ff65c, 0);

    while (1) {
        void *message;
        int doPeriodicProc = 0;

        (void)FUN_022c7c98(G_03805324, &message, 1);
        switch ((int)message) {
        case 1:
            doPeriodicProc = 1;
            break;
        case 2:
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
