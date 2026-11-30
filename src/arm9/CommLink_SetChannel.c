// decomp: module=unk_autoload_0 addr=0x0232a4fc name=CommLink_SetChannel
#include "include/comm_link.h"

/* Only while idle (state 0 or 1). */
void CommLink_SetChannel(u16 channel)
{
    if (Comm_GetState() == 0 || Comm_GetState() == 1) {
        G_023bd698.channel = channel;
    }
}
