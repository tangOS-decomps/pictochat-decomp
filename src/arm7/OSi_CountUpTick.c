// decomp: module=arm7 addr=0x022c61f4 name=OSi_CountUpTick
// flags: -O4,s -noThumb
#include "include/nitro/os/tick.h"

// Timer 0 overflow handler: bumps the tick counter, restarts the timer when asked,
// and re-arms itself.

typedef unsigned long long OSTick;

typedef struct OSiTickStatics {
    unsigned short useTick;
    unsigned short pad;
    int needResetTimer;
    OSTick tickCounter;
} OSiTickStatics;

extern OSiTickStatics G_038051f0;
extern void FUN_037fc264(int timer, void (*callback)(void *), void *arg); /* OSi_EnterTimerCallback (WRAM) */
extern void FUN_037fdc84(void *arg);  /* this function, WRAM */

#define REG_TM0CNT_L    (*(volatile unsigned short *)0x04000100)
#define REG_TM0CNT_H    (*(volatile unsigned short *)0x04000102)

void OSi_CountUpTick(void)
{
    G_038051f0.tickCounter++;
    if (G_038051f0.needResetTimer) {
        REG_TM0CNT_H = 0;
        REG_TM0CNT_L = 0;
        REG_TM0CNT_H = 0xc1;
        G_038051f0.needResetTimer = 0;
    }
    FUN_037fc264(0, FUN_037fdc84, 0);
}
