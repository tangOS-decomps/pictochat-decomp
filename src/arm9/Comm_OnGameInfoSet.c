// decomp: module=unk_autoload_0 addr=0x0232b09c name=Comm_OnGameInfoSet
#include "include/comm_state.h"

#pragma thumb on

BOOL Comm_HandleRequest(void);
void Comm_SetState(int state);
void Comm_StartWMMP(void);

void Comm_OnGameInfoSet(const CommCallbackArg *arg)
{
    if (Comm_HandleRequest()) {
        return;
    }
    if (arg->result == 0) {
        if (G_023bd698.unk_1c != 0) {
            Comm_StartWMMP();
        }
    } else if (G_023bd698.unk_1c != 0) {
        Comm_SetState(12);
    }
}
