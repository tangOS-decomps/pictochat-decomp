#include "include/comm_state.h"

// The Comm_RequestEnd shape, setting the state word to 0xb instead of clearing it.

void Comm_RequestStop(void)
{
    if (Comm_GetState() != 0) {
        G_023bd5e0.endMode = 0xb;
        Comm_BeginRequest(Comm_OnBeginRequest, 1);
    }
}
