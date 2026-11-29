// decomp: module=unk_autoload_0 addr=0x023201fc name=Boot_ApplyScreenSettingsStep
#include "include/nds/types.h"

typedef struct {
    u16 language : 3;
    u16 gbaScreen : 1;
    u16 backlight : 2;
    u16 unk_6 : 10;
} UserConfig;

typedef struct {
    u32 unk_0 : 4;
    u32 unk_4 : 1;
    u32 unk_5 : 27;
} UnkStatus;

#define USER_CONFIG ((UserConfig *)0x02FFFCE4)

static inline u32 UserConfig_GetBacklight(void)
{
    return USER_CONFIG->backlight;
}

extern int FUN_02322800(int, u16, void (*callback)(int, int), int arg);
extern UnkStatus *FUN_0232254c(void);
extern int FUN_02339318(int, int, void (*callback)(int, int), int arg);
extern void FUN_02331dac(void);
extern void FUN_02331ef0(void *alarm);
extern void FUN_02331ea8(void *alarm, u64 ticks, void (*handler)(void *), void *arg);
extern void FUN_023202a4(void *arg);

extern u8 gMainAlarm[];
extern u32 gUnk_0236a1a0[];

void Boot_ApplyScreenSettingsStep(int result, int step)
{
    int retry = 0;

    if (result == 0) {
        switch (step) {
        case 0:
            if (FUN_02322800(4, UserConfig_GetBacklight(), Boot_ApplyScreenSettingsStep, 1)) {
                retry = 1;
            }
            break;
        case 1: {
            int screen = 2;
            if (FUN_0232254c()->unk_4) {
                screen = USER_CONFIG->gbaScreen;
            }
            if (FUN_02339318(screen, 1, Boot_ApplyScreenSettingsStep, 2)) {
                retry = 1;
            }
            break;
        }
        case 2:
            gUnk_0236a1a0[0] = 1;
            FUN_02331dac();
            break;
        }
    } else {
        retry = 1;
        step--;
    }

    if (retry) {
        FUN_02331ef0(gMainAlarm);
        FUN_02331ea8(gMainAlarm, 0x20B, FUN_023202a4, (void *)step);
    }
}
