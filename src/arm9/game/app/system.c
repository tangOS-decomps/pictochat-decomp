// flags: -O4,p
#include "include/system_state.h"
#include "include/game_common.h"
#include "include/input.h"

#pragma push
#pragma thumb on
#pragma optimize_for_size on

void System_InitState(void)
{
    G_0238e1dc.flags = 0;
    G_0238e1dc.frameCount = 0;
    G_0238e1dc.flags |= 0x200;
    G_0238e1dc.flags |= 0x400;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

SystemState *System_GetState(void)
{
    return &G_0238e1dc;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define REG_KEYINPUT (*(vu16 *)0x04000130)
#define HW_BUTTON_XY_BUF (*(vu16 *)0x02FFFFA8)
#define PAD_ALL_MASK 0x2FFF
#define PAD_KEY_RIGHT 0x0010
#define PAD_KEY_LEFT 0x0020
#define PAD_KEY_UP 0x0040
#define PAD_KEY_DOWN 0x0080

/* Pad read that drops right while left is held and down while up is held. */
u16 Input_ReadPad(void)
{
    u16 keys = (u16)(((REG_KEYINPUT | HW_BUTTON_XY_BUF) ^ PAD_ALL_MASK) & PAD_ALL_MASK);

    return (u16)(keys & ~((keys & PAD_KEY_UP) << 1) & ~((keys & PAD_KEY_LEFT) >> 1));
}
#pragma pop
