// decomp: module=unk_autoload_0 addr=0x02329bf0 name=Comm_ForceState
#include "include/comm_state.h"

/* Like Comm_SetState, but replaces any state other than 14. */
void Comm_ForceState(int state)
{
    if (G_023bd5e0.state != 14) {
        G_023bd5e0.state = state;
    }
}
