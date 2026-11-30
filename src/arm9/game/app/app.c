// flags: -O4,p
#include "include/chat_scene.h"
#include "include/nitro/gx/gx.h"
#include "include/comm_state.h"
#include "include/chat_log.h"

void App_ClearVramUploaded(void)
{
    G_0239c914.vramUploaded = FALSE;
}

BOOL App_IsVramUploaded(void)
{
    return G_0239c914.vramUploaded;
}

u32 *FUN_023260bc(void)
{
    return &G_0239c92c;
}

BOOL App_IsScreenActive(void)
{
    if (G_0239c914.state == 2) {
        return TRUE;
    }
    return FALSE;
}

#define REG_DISPCNT    (*(vu32 *)0x04000000)
#define REG_DB_DISPCNT (*(vu32 *)0x04001000)

extern BOOL ButtonBar_ItemHasString(int stringId, int index);
extern void FUN_02324608(BOOL fromChat);
extern void Comm_StopAndWait(void);

void App_OnSleep(void *arg)
{
    GX_DispOff();
    REG_DB_DISPCNT &= ~0x10000;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (0 << 8);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (0 << 8);
    FUN_02324608(ButtonBar_ItemHasString(0x1f, 0));
    FUN_0232647c();
    G_0239c914.nextScreen = 0;
    G_0239c914.screen = 1;
    G_0239c914.state = 1;
    Comm_ResetPeers(FALSE);
    if (Comm_GetState() != COMM_STATE_ENDED) {
        Comm_StopAndWait();
    }
}

extern void RoomSelect_OnWake(void);

void App_OnWake(void *arg)
{
    RoomSelect_OnWake();
}

#pragma push
#pragma thumb on
#pragma optimize_for_size on

void FUN_02326470(void)
{
    G_0239c930.unk_28 = 0;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

void FUN_0232647c(void)
{
    G_0239c930.unk_28 = 20;
}
#pragma pop
