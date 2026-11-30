// flags: -O4,p
#include "include/chat_scene.h"
#include "include/clock.h"
#include "include/system_state.h"

#pragma push
#pragma thumb on
#pragma optimize_for_size on

void ChatScene_TickClock(void)
{
    RTCTime time;

    Clock_GetTime(&time);
    if (System_GetState()->frameCount % CLOCK_TICK_FRAMES == 0) {
        G_0239c914.clockTick = TRUE;
    }
}
#pragma pop
