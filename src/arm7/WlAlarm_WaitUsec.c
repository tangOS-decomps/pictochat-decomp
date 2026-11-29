// decomp: module=arm7 addr=0x022c3bd4 name=WlAlarm_WaitUsec
// flags: -O4,s -noThumb
// Matches only under 2.0/sp2p2..sp2p4 (the 64-bit tick conversion).

// Arms the wireless alarm at work+0x634 to fire `handler` after `usec`
// microseconds and spins until the handler clears the flag it is handed.
typedef unsigned long long OSTick;
typedef void (*OSAlarmHandler)(void *arg);

typedef struct WlWork {
    unsigned char pad0[0x634];
    unsigned char alarm[0x2c];   /* +0x634 OSAlarm */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern void OS_SetAlarm(void *alarm, OSTick tick, OSAlarmHandler handler, void *arg);

void WlAlarm_WaitUsec(unsigned int usec, OSAlarmHandler handler)
{
    volatile int waiting = 1;

    OS_SetAlarm(WL_WORK->alarm, ((OSTick)usec * 33514) / 64 / 1000, handler, (void *)&waiting);
    while (waiting != 0) {
    }
}
