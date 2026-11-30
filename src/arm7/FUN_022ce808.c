// decomp: module=arm7 addr=0x022ce808 name=FUN_022ce808
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Sets the child's MP data size: clamped to 0x200 into mp_childMaxSize and
// mp_childSize, then the size plus 2 as the receive side on a parent (aid 0)
// or the send side on a child.
void FUN_022ce808(u16 size)
{
    WMStatus *status = wmspW.status;
    if (size > 0x200) size = 0x200;
    status->mp_childMaxSize = size;
    status->mp_childSize = size;
    if (status->aid == 0) {
        status->mp_maxRecvSize = (u16)(size + 2);
        status->mp_recvSize = (u16)(size + 2);
    } else {
        status->mp_maxSendSize = (u16)(size + 2);
        status->mp_sendSize = (u16)(size + 2);
    }
}
