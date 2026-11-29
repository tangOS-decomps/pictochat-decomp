// decomp: module=unk_autoload_0 addr=0x023211b4 name=Input_Update
#pragma optimize_for_size on
#include "include/input.h"

#define REG_KEYINPUT (*(vu16 *)0x04000130)
#define PAD_EXT_BUTTONS (*(vu16 *)0x02FFFFA8)   /* X/Y/debug/hinge, mirrored by the ARM7 */
#define PAD_ALL_MASK 0x2FFF
#define PAD_KEY_RIGHT 0x0010
#define PAD_KEY_LEFT  0x0020
#define PAD_KEY_UP    0x0040
#define PAD_KEY_DOWN  0x0080

typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TouchRaw;

extern void TP_RequestSamplingAsync(void);
extern int TP_WaitRawResult(TouchRaw *raw);
extern void TP_GetCalibratedPoint(TouchSample *out, const TouchRaw *raw);

void Input_Update(void)
{
    u16 pad;
    int changed;
    TouchRaw raw;
    TouchSample sample;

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
