// decomp: module=unk_autoload_0 addr=0x02325d28 name=ChatScene_TickClock
#include "include/chat_scene.h"
#include "include/clock.h"
#include "include/system_state.h"

#pragma thumb on
#pragma optimize_for_size on

void ChatScene_TickClock(void)
{
    ClockTime time;

    Clock_GetTime(&time);
    if (System_GetState()->frameCount % CLOCK_TICK_FRAMES == 0) {
        G_0239c914.clockTick = TRUE;
    }
}
