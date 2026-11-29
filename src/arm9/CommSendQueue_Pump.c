// decomp: module=unk_autoload_0 addr=0x0232c184 name=CommSendQueue_Pump
#include "include/comm_state.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

#define SEND_PRIORITY 2

BOOL CommRing_IsEmpty(CommRing *ring);
BOOL CommRing_Pop(CommRing *ring, void *dest, u32 size);
void CommSendQueue_OnSent(void *arg);

void CommSendQueue_Pump(void)
{
    CommSendItem item;
    int result;

    if (CommRing_IsEmpty(&G_023bd878)) {
        return;
    }
    MI_CpuFill8(&item, 0, sizeof(item));
    CommRing_Pop(&G_023bd878, &item, sizeof(item));
    result = WM_SetMPDataToPortEx(CommSendQueue_OnSent, item.arg, item.data, item.size, item.aidMask, item.port, SEND_PRIORITY);
    if (result == 2 || result == 7) {
        G_023bd874 = TRUE;
    }
}
