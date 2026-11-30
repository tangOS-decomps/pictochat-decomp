// decomp: module=unk_autoload_0 addr=0x02329bd8 name=Comm_SetState
#include "include/comm_state.h"

/* A failure state (12 and up) sticks: only 14 may replace it. */
void Comm_SetState(int state)
{
    if (G_023bd5e0.state < 12 || state == 14) {
        G_023bd5e0.state = state;
    }
}
