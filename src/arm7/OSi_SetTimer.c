// decomp: module=arm7 addr=0x022c6300 name=OSi_SetTimer
// flags: -O4,s -noThumb

typedef unsigned long long OSTick;

typedef struct OSAlarm {
    void (*handler)(void *arg);
    void *arg;
    unsigned int tag;
    OSTick fire;
} OSAlarm;

extern OSTick OS_GetTick(void);
extern void OSi_EnterTimerCallback(int timerNo, void (*callback)(void *), void *arg);
extern void OS_EnableIrqMask(unsigned int mask);
extern void FUN_037fe118(void *arg);

#define REG_TM1CNT_L    (*(volatile unsigned short *)0x04000104)
#define REG_TM1CNT_H    (*(volatile unsigned short *)0x04000106)
#define OS_IE_TIMER1    0x10

/* Programs timer 1 to fire when the alarm's tick comes due. */
void OSi_SetTimer(OSAlarm *alarm)
{
    long long delta;
    OSTick tick = OS_GetTick();
    unsigned short timerCount;

    REG_TM1CNT_H = 0;
    delta = (long long)(alarm->fire - tick);
    OSi_EnterTimerCallback(1, FUN_037fe118, 0);

    if (delta < 0) {
        timerCount = (unsigned short)~1;
    } else if (delta < 0x10000) {
        timerCount = (unsigned short)~delta;
    } else {
        timerCount = 0;
    }
    REG_TM1CNT_L = timerCount;
    REG_TM1CNT_H = 0xc1;    /* enable, IRQ, prescaler /64 */
    OS_EnableIrqMask(OS_IE_TIMER1);
}
