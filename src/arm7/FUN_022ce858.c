// decomp: module=arm7 addr=0x022ce858 name=FUN_022ce858
#include "include/wm_sp_arm7.h"

// Sets mp_parentSize without touching the maximums.
void FUN_022ce858(u16 size)
{
    WMStatus *status = wmspW.status;
    status->mp_parentSize = size;
    if (status->aid == 0) {
        status->mp_sendSize = size + 4;
    } else {
        status->mp_recvSize = size + 4;
    }
}
