// decomp: module=unk_autoload_0 addr=0x023260d8 name=FUN_023260d8
#include "include/game_common.h"

#define REG_DISPCNT    (*(vu32 *)0x04000000)
#define REG_DB_DISPCNT (*(vu32 *)0x04001000)

typedef struct {
    s32 screen;
    s32 state;
    BOOL exitRequested;
    u32 unk_c;
    BOOL vramUploaded;
    s32 nextScreen;
} AppState;

extern AppState G_0239c914;

extern void FUN_02336334(void);   /* GX_DispOff */
extern BOOL ButtonBar_ItemHasString(int stringId, int index);
extern void FUN_02324608(BOOL fromChat);
extern void FUN_0232647c(void);
extern void Comm_ResetPeers(int unk);
extern int Comm_GetState(void);
extern void Comm_StopAndWait(void);

void FUN_023260d8(void *arg)
{
    FUN_02336334();
    REG_DB_DISPCNT &= ~0x10000;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (0 << 8);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (0 << 8);
    FUN_02324608(ButtonBar_ItemHasString(0x1f, 0));
    FUN_0232647c();
    G_0239c914.nextScreen = 0;
    G_0239c914.screen = 1;
    G_0239c914.state = 1;
    Comm_ResetPeers(FALSE);
    if (Comm_GetState() != 14) {
        Comm_StopAndWait();
    }
}
