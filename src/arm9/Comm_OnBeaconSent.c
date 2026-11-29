// decomp: module=unk_autoload_0 addr=0x0232ab40 name=Comm_OnBeaconSent
#include "include/comm_state.h"

#pragma thumb on

#define COMM_TAG_LINK_UPDATE 0xe34d
#define TICKS_PER_64MS       0x82ea   /* (ticks << 6) / this = milliseconds */

void FUN_0232aabc(void);
u64 FUN_02331ca8(void);
void FUN_02329bd8(int state);
void Comm_BeginRequest(CommCallback callback, BOOL force);
void Comm_OnLinkClosed(void *arg);
void Comm_SetGameInfo(u16 tag, u8 unk_5);
void FUN_0232b064(void);

void Comm_OnBeaconSent(const CommParentEventArg *arg)
{
    if (G_023bd698.unk_58 == 0) {      /* host timeout in ms, set by CommLink_ArmTimer */
        return;
    }
    FUN_0232aabc();
    if (FUN_0232996c() == 4) {
        u64 elapsedMs = ((FUN_02331ca8() - *(u64 *)&G_023bd698.tickLo) << 6) / TICKS_PER_64MS;

        if (elapsedMs > (s32)G_023bd698.unk_58) {
            FUN_02329bd8(2);
            Comm_BeginRequest((CommCallback)Comm_OnLinkClosed, FALSE);
        }
    }
    if (G_023bd698.unk_38 != 0) {
        Comm_SetGameInfo(COMM_TAG_LINK_UPDATE, G_023bd698.memberCount);
        FUN_0232b064();
        G_023bd698.unk_38 = 0;
    }
}
