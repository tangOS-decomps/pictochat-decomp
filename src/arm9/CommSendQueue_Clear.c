// decomp: module=unk_autoload_0 addr=0x0232c0c4 name=CommSendQueue_Clear
#include "include/comm_ring.h"
#include "include/comm_send_queue.h"

void CommSendQueue_Clear(void)
{
    G_023bd874 = FALSE;
    CommRing_Clear(&G_023bd878);
}
