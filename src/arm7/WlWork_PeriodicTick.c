// decomp: module=arm7 addr=0x022d8a9c name=WlWork_PeriodicTick
// flags: -O4,s -noThumb

/// Timer tick work (no direct caller in arm7; most likely the handler given
// to WlWork_SetPeriodicAlarm): counts the tick at +0x3ec and queues the
// routine tasks (1,0xa), (2,0x12) and (1,0x11), plus (2,0x13) while +0x1fc is
// set and (2,0x15) while +0x3f4 is set.

typedef struct WlTickWork {
    unsigned char pad000[0x1fc];
    unsigned short flag1fc;         /* +0x1fc */
    unsigned char pad1fe[0x3ec - 0x1fe];
    int tickCount;                  /* +0x3ec */
    unsigned char pad3f0[0x3f4 - 0x3f0];
    unsigned short flag3f4;         /* +0x3f4 */
} WlTickWork;

extern void FUN_037c5628(int cls, int id);

void WlWork_PeriodicTick(void)
{
    WlTickWork *w = *(WlTickWork **)0x0380fff4;

    w->tickCount++;
    FUN_037c5628(1, 0xa);
    FUN_037c5628(2, 0x12);
    FUN_037c5628(1, 0x11);
    if (w->flag1fc != 0) {
        FUN_037c5628(2, 0x13);
    }
    if (w->flag3f4 != 0) {
        FUN_037c5628(2, 0x15);
    }
}
