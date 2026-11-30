#include "include/comm_state.h"

/* This console's MAC address, or NULL before WM is up. */
const u8 *Comm_GetMacAddress(void)
{
    if (Comm_GetState() == 0) {
        return NULL;
    }
    return G_023bd5e0.macAddress;
}
