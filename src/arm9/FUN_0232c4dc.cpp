//cpp
// decomp: module=unk_autoload_0 addr=0x0232c4dc name=FUN_0232c4dc
#include "include/wm_system.h"

extern "C" {

int FUN_0232c4dc(void)
{
    if (G_023bd8a0.initialized) {
        return WM_ERRCODE_SUCCESS;
    }
    return WM_ERRCODE_ILLEGAL_STATE;
}

}
