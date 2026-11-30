#include "include/comm_channel.h"

/* Only while idle (state 0 or 1). */
void CommChannels_SetScanChannel(u16 channel)
{
    if (Comm_GetState() == 0 || Comm_GetState() == 1) {
        G_023bd60c.scanChannel = channel;
    }
}
