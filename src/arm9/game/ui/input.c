// flags: -O4,p
#include "include/input.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/spi/tp.h"

#pragma push
#pragma optimize_for_size on

/* The same block as G_0236d50c, as the raw bytes the clear is given. */
extern u8 D_0236d50c[];

void Input_Init(void)
{
    MIi_CpuClearFast(0, D_0236d50c, sizeof(InputState));
    G_0236d50c.touchEnabled = TRUE;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define REG_KEYINPUT (*(vu16 *)0x04000130)
#define PAD_EXT_BUTTONS (*(vu16 *)0x02FFFFA8)   /* X/Y/debug/hinge, mirrored by the ARM7 */
#define PAD_ALL_MASK 0x2FFF
#define PAD_KEY_RIGHT 0x0010
#define PAD_KEY_LEFT  0x0020
#define PAD_KEY_UP    0x0040
#define PAD_KEY_DOWN  0x0080

void Input_Update(void)
{
    u16 pad;
    int changed;
    TPData raw;
    TPData sample;

    pad = (u16)(((REG_KEYINPUT | PAD_EXT_BUTTONS) ^ PAD_ALL_MASK) & PAD_ALL_MASK);
    /* Opposite directions cancel: LEFT drops RIGHT, UP drops DOWN. */
    pad = pad & ~((pad & PAD_KEY_UP) << 1) & ~((pad & PAD_KEY_LEFT) >> 1);

    changed = pad ^ G_0236d50c.held;
    G_0236d50c.trigger = pad & changed;
    G_0236d50c.release = ~pad & changed;
    G_0236d50c.held = pad;

    if (G_0236d50c.held & G_0236d50c.holdMask) {
        G_0236d50c.holdFrames++;
    } else {
        G_0236d50c.holdFrames = 0;
    }

    if (!G_0236d50c.touchEnabled) {
        return;
    }

    do {
        TP_RequestSamplingAsync();
    } while (TP_WaitRawResult(&raw) != 0);
    TP_GetCalibratedPoint(&sample, &raw);

    if (sample.validity != 0) {
        sample = G_0236d50c.lastSample;
        sample.touch = 0;
    }

    if (sample.touch != G_0236d50c.lastSample.touch) {
        G_0236d50c.touchState = sample.touch ? TOUCH_STATE_PRESSED : TOUCH_STATE_RELEASED;
        G_0236d50c.touchFrames = 0;
    } else if (sample.touch) {
        G_0236d50c.touchState = TOUCH_STATE_HELD;
        G_0236d50c.touchFrames++;
    } else {
        G_0236d50c.touchState = TOUCH_STATE_NONE;
    }

    if (sample.touch) {
        G_0236d50c.touchX = sample.x;
        G_0236d50c.touchY = sample.y;
    }
    G_0236d50c.touching = sample.touch;
    G_0236d50c.lastSample = sample;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

int Input_GetTrigger(int mask)
{
    return mask & G_0236d50c.trigger;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

int Input_GetHeld(int mask)
{
    return mask & G_0236d50c.held;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

int Input_GetRelease(int mask)
{
    return mask & G_0236d50c.release;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

u16 Input_IsTouching(void)
{
    return G_0236d50c.touching;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

TouchState Input_GetTouchState(void)
{
    return G_0236d50c.touchState;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

u16 Input_GetTouchX(void)
{
    return G_0236d50c.touchX;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

u16 Input_GetTouchY(void)
{
    return G_0236d50c.touchY;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Input_EnableTouch(void)
{
    G_0236d50c.touchEnabled = TRUE;
}
#pragma pop
