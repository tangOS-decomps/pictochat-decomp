#ifndef REPEAT_TIMER_H
#define REPEAT_TIMER_H

#include "include/game_common.h"

/* Hold-to-repeat timer: due at firstDelay, then every (repeatAt - firstDelay) frames. */
typedef struct {
    u16 count;
    u16 firstDelay;
    u16 repeatAt;
    u16 fired;
} RepeatTimer;

/* Button auto-repeat built on a RepeatTimer. */
typedef struct {
    RepeatTimer timer;
    u16 mask;
    u16 heldKeys;
} KeyRepeat;

extern KeyRepeat G_0239c108;
/* The same timer as G_0239c108.timer. The ROM refers to it under its own
   symbol (a second literal pool word), so the code does too. */
extern RepeatTimer KeyRepeatTimer_0239c108;

#ifdef __cplusplus
extern "C" {
#endif
void RepeatTimer_InitDefault(RepeatTimer *timer);
void RepeatTimer_Init(RepeatTimer *timer, int firstDelay, int period);
void RepeatTimer_Step(RepeatTimer *timer);
void RepeatTimer_Reset(RepeatTimer *timer);
BOOL RepeatTimer_IsDue(const RepeatTimer *timer);
u16 RepeatTimer_HasFired(const RepeatTimer *timer);
int Input_GetTrigger(int mask);
int Input_GetHeld(int mask);

void KeyRepeat_Init(u16 mask);
void KeyRepeat_Update(void);
u16 KeyRepeat_GetRepeated(void);
u16 Input_GetPressedOrRepeated(void);
#ifdef __cplusplus
}
#endif

#endif
