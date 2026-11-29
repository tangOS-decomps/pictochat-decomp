// decomp: module=unk_autoload_0 addr=0x0232ab40 name=Comm_OnBeaconSent
#include "include/comm_state.h"
#include "include/nitro/os/tick.h"

#pragma thumb on

#define COMM_TAG_LINK_UPDATE 0xe34d
#define TICKS_PER_64MS       0x82ea   /* (ticks << 6) / this = milliseconds */

void CommLink_CancelTimer(void);
void Comm_SetState(int state);
void Comm_BeginRequest(CommCallback callback, BOOL force);
void Comm_OnLinkClosed(void *arg);
void Comm_SetGameInfo(u16 tag, u8 unk_5);
void Comm_SetWMGameInfo(void);

void Comm_OnBeaconSent(const CommParentEventArg *arg)
{
    if (G_023bd698.unk_58 == 0) {      /* host timeout in ms, set by CommLink_ArmTimer */
        return;
    }
    CommLink_CancelTimer();
    if (Comm_GetState() == 4) {
        u64 elapsedMs = ((OS_GetTick() - *(u64 *)&G_023bd698.tickLo) << 6) / TICKS_PER_64MS;

        if (elapsedMs > (s32)G_023bd698.unk_58) {
            Comm_SetState(2);
            Comm_BeginRequest((CommCallback)Comm_OnLinkClosed, FALSE);
        }
    }
    if (G_023bd698.unk_38 != 0) {
        Comm_SetGameInfo(COMM_TAG_LINK_UPDATE, G_023bd698.memberCount);
        Comm_SetWMGameInfo();
        G_023bd698.unk_38 = 0;
    }
}
