// decomp: module=arm7 addr=0x022c68d8 name=OS_SetVAlarm
// flags: -O4,s -noThumb

// Arms an alarm block: samples VCOUNT, converts it to a wrap count via
// OSi_UpdateVFrame (bumping by one when the requested scanline has already gone
// past this frame), records the period/handler/argument and hands the block to
// the scheduler at OSi_InsertVAlarm.  Runs with interrupts masked throughout, and
// traps through OS_Terminate if the block is null or still linked.
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/valarm.h"

void OS_SetVAlarm(OSVAlarm *alarm, s16 count, s16 delay, OSVAlarmHandler handler, void *arg)
{
    u32 state = OS_DisableInterrupts();
    s32 vcount;
    s32 frame;

    if (alarm == NULL || alarm->handler != NULL) {
        OS_Terminate();
    }

    vcount = reg_GX_VCOUNT;
    frame = OSi_UpdateVFrame(vcount);
    alarm->period = FALSE;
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
