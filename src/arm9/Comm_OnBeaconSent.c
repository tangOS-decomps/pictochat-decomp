// decomp: module=unk_autoload_0 addr=0x0232ab40 name=Comm_OnBeaconSent
#include "include/comm_link.h"
#include "include/nitro/os/tick.h"

#define COMM_TAG_LINK_UPDATE 0xe34d
#define TICKS_PER_64MS       0x82ea   /* (ticks << 6) / this = milliseconds */

void Comm_OnBeaconSent(const WMStartParentCallback *arg)
{
    if (G_023bd698.timeoutMs == 0) {      /* set by CommLink_ArmTimer */
        return;
    }
    CommLink_CancelTimer();
    if (Comm_GetState() == 4) {
        u64 elapsedMs = ((OS_GetTick() - *(u64 *)&G_023bd698.tickLo) << 6) / TICKS_PER_64MS;

        if (elapsedMs > (s32)G_023bd698.timeoutMs) {
            Comm_SetState(2);
            Comm_BeginRequest(Comm_OnLinkClosed, FALSE);
        }
    }
    if (G_023bd698.unk_38 != 0) {
        Comm_SetGameInfo(COMM_TAG_LINK_UPDATE, G_023bd698.memberCount);
        Comm_SetWMGameInfo();
        G_023bd698.unk_38 = 0;
    }
}
