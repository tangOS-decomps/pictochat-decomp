// decomp: module=unk_autoload_0 addr=0x0232270c name=System_CheckBootButtons
#include "include/system_state.h"
#include "include/nitro/os/interrupt.h"

#pragma thumb on
#pragma optimize_for_size on

typedef struct {
    u16 language : 3;
    u16 unk_3 : 3;
    u16 unk_6 : 1;
    u16 unk_7 : 9;
} LauncherFlags;

typedef struct {
    u32 unk_0 : 3;
    u32 unk_3 : 1;
    u32 unk_4 : 1;          /* 0x10: set by the checks below */
    u32 unk_5 : 1;
    u32 unk_6 : 1;
    u32 unk_7 : 1;
    u32 unk_8 : 1;
    u32 unk_9 : 23;
} SystemFlags;

#define HW_LAUNCHER_FLAGS   (*(LauncherFlags *)0x02fffce4)
#define HW_BOOT_FLAGS       (*(vu32 *)0x02fff890)
#define FLAGS(state)        (*(SystemFlags *)&(state)->flags)
#define PAD_BUTTON_B        0x0002
#define PAD_EXIT_COMBO      0x0e03
#define HOLD_FRAMES_MAX     30

extern u16 Input_ReadPad(void);

static inline BOOL Boot_HasFlag(u32 mask)
{
    return (HW_BOOT_FLAGS & mask) ? TRUE : FALSE;
}

void System_CheckBootButtons(void)
{
    SystemState *state = System_GetState();
    u16 keys = Input_ReadPad();
    int frames;

    if (FLAGS(state).unk_6) {
        return;
    }
    if (FLAGS(state).unk_8 && (keys & PAD_EXIT_COMBO) == PAD_EXIT_COMBO) {
        state->flags |= 0x10;
        return;
    }
    if (!HW_LAUNCHER_FLAGS.unk_6) {
        return;
    }
    if (!Boot_HasFlag(1)) {
        return;
    }
    if (FLAGS(state).unk_3) {
        return;
    }
    if (!Boot_HasFlag(2)) {
        state->flags |= 0x10;
        return;
    }
    for (frames = 0; keys & PAD_BUTTON_B; ) {
        OS_WaitVBlankIntr();
        keys = Input_ReadPad();
        if (++frames >= HOLD_FRAMES_MAX) {
            state->flags |= 0x10;
            return;
        }
    }
}
