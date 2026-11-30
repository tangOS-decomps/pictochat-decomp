// decomp: module=unk_autoload_0 addr=0x0232c184 name=CommSendQueue_Pump
#include "include/comm_ring.h"
#include "include/comm_send_queue.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/wm/wm.h"

#define SEND_PRIORITY 2

void CommSendQueue_Pump(void)
{
    CommSendItem item;
    int result;

    if (CommRing_IsEmpty(&G_023bd878)) {
        return;
    }
    MI_CpuFill8(&item, 0, sizeof(item));
    CommRing_Pop(&G_023bd878, &item, sizeof(item));
    /* The completion callback rides along as the send's arg. */
    result = WM_SetMPDataToPortEx(CommSendQueue_OnSent, (void *)item.callback, item.data, item.size, item.aidMask, item.port, SEND_PRIORITY);
    if (result == 2 || result == 7) {
        G_023bd874 = TRUE;
    }
}
