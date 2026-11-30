#include "include/comm_send_queue.h"

void CommSendQueue_Release(void)
{
    CommRing_Release(&G_023bd878);
}
