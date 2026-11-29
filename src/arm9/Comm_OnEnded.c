// decomp: module=unk_autoload_0 addr=0x02329af4 name=Comm_OnEnded
#include "include/comm_state.h"

void Comm_SetState(int state);
void Comm_Release(void);

void Comm_OnEnded(void *arg)
{
    const WMCallback *cb = arg;

    if (cb->errcode == 0) {
        if (G_023bd5e0.endMode == 0) {
            Comm_Release();
            Comm_SetState(0);
        } else if (G_023bd5e0.endMode == 11) {
            Comm_SetState(11);
        }
    } else {
        Comm_SetState(12);
    }
}
