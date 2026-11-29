// decomp: module=unk_autoload_0 addr=0x0232add0 name=Comm_OnParentParamSet
#include "include/comm_state.h"

void Comm_SetState(int state);
void Comm_StartWMParent(void);

void Comm_OnParentParamSet(const CommCallbackArg *arg)
{
    if (arg->result == 0) {
        Comm_StartWMParent();
    } else {
        Comm_SetState(12);
    }
}
