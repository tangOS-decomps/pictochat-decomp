// decomp: module=arm7 addr=0x022c6968 name=OS_SetPeriodicVAlarm
// flags: -O4,s -noThumb

// Fills in an alarm descriptor and queues it.  Runs with interrupts masked.
// The tick stamp comes from OSi_UpdateVFrame fed with the live VCOUNT; if the
// requested scanline has already gone past this frame the stamp is bumped to
// the next one.  A null descriptor, or one that is still armed, trips
// OS_Terminate.
// NOTE: verify with --size 0x90, not funcs.json's 0x8c - the stated size
// excludes this function's own trailing pool word.
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/valarm.h"

void OS_SetPeriodicVAlarm(OSVAlarm *alarm, s16 count, s16 delay, OSVAlarmHandler handler, void *arg)
{
    u32 state = OS_DisableInterrupts();
    s32 vcount;
    s32 frame;

    if (alarm == NULL || alarm->handler != NULL) {
        OS_Terminate();
    }

    vcount = reg_GX_VCOUNT;
    frame = OSi_UpdateVFrame(vcount);

    alarm->period = TRUE;
    alarm->fire = count;
    if (count <= vcount) {
        frame = frame + 1;
    }
    alarm->frame = frame;
    alarm->delay = delay;
    alarm->handler = handler;
    alarm->arg = arg;
    alarm->canceled = FALSE;

    OSi_InsertVAlarm(alarm);
    OS_RestoreInterrupts(state);
}
