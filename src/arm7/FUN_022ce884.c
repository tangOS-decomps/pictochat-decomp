// decomp: module=arm7 addr=0x022ce884 name=FUN_022ce884
// flags: -noThumb
#include "include/wm_sp_arm7.h"

// Sets mp_childSize without touching the maximums.
void FUN_022ce884(u16 size)
{
    WMStatus *status = wmspW.status;
    status->mp_childSize = size;
    if (status->aid == 0) {
        status->mp_recvSize = size + 2;
    } else {
        status->mp_sendSize = size + 2;
    }
}
