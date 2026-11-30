// decomp: module=unk_autoload_0 addr=0x0232270c name=System_CheckBootButtons
#include "include/input.h"
#include "include/system_state.h"
#include "include/owner_info.h"
#include "include/nitro/os/interrupt.h"

#pragma thumb on
#pragma optimize_for_size on

#define HW_BOOT_FLAGS       (*(vu32 *)0x02fff890)
#define PAD_BUTTON_B        0x0002
#define SYSTEM_EXIT_COMBO   0x0e03  /* A + B + L + X + Y */
#define HOLD_FRAMES_MAX     30

static inline BOOL Boot_HasFlag(u32 mask)
{
    return (HW_BOOT_FLAGS & mask) ? TRUE : FALSE;
}

void System_CheckBootButtons(void)
{
    SystemState *state = System_GetState();
    u16 keys = Input_ReadPad();
    int frames;

    if (state->flagBits.noBootButtonCheck) {
        return;
    }
    if (state->flagBits.exitComboEnabled && (keys & SYSTEM_EXIT_COMBO) == SYSTEM_EXIT_COMBO) {
        state->flags |= SYSTEM_FLAG_USER_SCREEN_ONLY;
        return;
    }
    if (!USER_INFO_FLAGS->autoBoot) {
        return;
    }
    if (!Boot_HasFlag(1)) {
        return;
    }
    if (state->flagBits.noHoldBCheck) {
        return;
    }
    if (!Boot_HasFlag(2)) {
        state->flags |= SYSTEM_FLAG_USER_SCREEN_ONLY;
        return;
    }
    for (frames = 0; keys & PAD_BUTTON_B; ) {
        OS_WaitVBlankIntr();
        keys = Input_ReadPad();
        if (++frames >= HOLD_FRAMES_MAX) {
            state->flags |= SYSTEM_FLAG_USER_SCREEN_ONLY;
            return;
        }
    }
}
