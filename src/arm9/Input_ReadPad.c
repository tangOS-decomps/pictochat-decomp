// decomp: module=unk_autoload_0 addr=0x023226d4 name=Input_ReadPad
#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/input.h"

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
