// decomp: module=unk_autoload_0 addr=0x02329af4 name=FUN_02329af4
#include "include/comm_state.h"

void Comm_SetState(int state);
void Comm_Release(void);

void FUN_02329af4(const CommCallbackArg *arg)
{
    if (arg->result == 0) {
        if (G_023bd5e0.unk_8 == 0) {
            Comm_Release();
            Comm_SetState(0);
        } else if (G_023bd5e0.unk_8 == 11) {
            Comm_SetState(11);
        }
    } else {
        Comm_SetState(12);
    }
}
