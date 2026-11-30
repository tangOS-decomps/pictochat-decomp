#include "include/comm_send_queue.h"

/* TRUE when nothing is queued and no send is in flight. */
BOOL CommSendQueue_IsIdle(void)
{
    if (CommRing_IsEmpty(&G_023bd878) && !G_023bd874) {
        return TRUE;
    }
    return FALSE;
}
