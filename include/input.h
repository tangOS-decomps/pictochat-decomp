#ifndef INPUT_H
#define INPUT_H

#include "include/game_common.h"
#include "include/tp.h"

typedef enum {
    TOUCH_STATE_NONE = 0,
    TOUCH_STATE_PRESSED = 1,
    TOUCH_STATE_HELD = 2,
    TOUCH_STATE_RELEASED = 3
} TouchState;

typedef struct {
    u32 holdFrames;         /* 0x00: frames any holdMask key has been held */
    u16 trigger;            /* 0x04 */
    u16 held;               /* 0x06 */
    u16 release;            /* 0x08 */
    u16 holdMask;           /* 0x0a */
    TPData lastSample;      /* 0x0c: last calibrated touch-panel sample */
    u16 touchX;             /* 0x14: last touched position */
    u16 touchY;             /* 0x16 */
    u32 touchFrames;        /* 0x18 */
    TouchState touchState;  /* 0x1c */
    u16 touching;           /* 0x20 */
    u16 pad_22;
    BOOL touchEnabled;      /* 0x24 */
} InputState;

extern InputState G_0236d50c;

#endif
