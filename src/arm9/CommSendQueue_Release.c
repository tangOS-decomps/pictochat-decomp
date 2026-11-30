// decomp: module=unk_autoload_0 addr=0x0232c0b4 name=CommSendQueue_Release
#include "include/comm_send_queue.h"

void CommSendQueue_Release(void)
{
    CommRing_Release(&G_023bd878);
}
