#ifndef OS_TICK_H
#define OS_TICK_H

// NitroSDK os_tick.c / os_timer.c: a 64-bit tick counter driven by hardware
// timer 0, and the record of which timers the SDK has claimed.

#include "include/os_irq.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef u64 OSTick;

#define reg_OS_TM0CNT_L (*(vu16 *)0x04000100)
#define reg_OS_TM0CNT_H (*(vu16 *)0x04000102)

// Timer 0 running with its overflow interrupt, prescaler /64.
#define OSi_TICK_TIMER_CONTROL 0xc1

#define OS_TIMER_0 0

// File-local data of os_tick.c, addressed from its start.
typedef struct OSTickStatics {
    u16 useTick;            // 0x00
    u16 unk_02;
    u32 needResetTimer;     // 0x04
    vu64 tickCounter;       // 0x08: timer 0 overflows so far
} OSTickStatics;

extern OSTickStatics G_023c0ae0;
#define OSi_UseTick G_023c0ae0.useTick
#define OSi_NeedResetTimer G_023c0ae0.needResetTimer
#define OSi_TickCounter G_023c0ae0.tickCounter

// os_timer.c: one bit per hardware timer the SDK has reserved.
extern vu16 G_023c0adc;
#define OSi_TimerReserved G_023c0adc

void OSi_CountUpTick(void);    // OSi_CountUpTick (no symbols.txt row)

void OSi_SetTimerReserved(int timerNum);
void OSi_UnsetTimerReserved(int timerNum);
void OS_InitTick(void);
int OS_IsTickAvailable(void);
OSTick OS_GetTick(void);
u16 OS_GetTickLo(void);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);

#ifdef __cplusplus
}
#endif

#endif // OS_TICK_H
