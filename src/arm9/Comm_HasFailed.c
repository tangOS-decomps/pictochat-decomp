#include "include/comm_state.h"

BOOL Comm_HasFailed(void)
{
    return G_023bd5e0.state >= COMM_STATE_FAILED;
}
