// decomp: module=unk_autoload_0 addr=0x02329bf0 name=Comm_ForceState
#include "include/comm_state.h"

/* Like Comm_SetState, but replaces any state other than COMM_STATE_ENDED. */
void Comm_ForceState(int state)
{
    if (G_023bd5e0.state != COMM_STATE_ENDED) {
        G_023bd5e0.state = state;
    }
}
