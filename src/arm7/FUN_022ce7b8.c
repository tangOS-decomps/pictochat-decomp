// decomp: module=arm7 addr=0x022ce7b8 name=FUN_022ce7b8
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Sets the parent's MP data size: clamped to 0x200 into mp_parentSize and
// mp_parentMaxSize, then the size plus 4 as the send side on a parent
// (aid 0) or the receive side on a child.
void FUN_022ce7b8(u16 size)
{
    WMStatus *status = wmspW.status;

    if (size > 0x200) {
        size = 0x200;
    }
    status->mp_parentSize = size;
    status->mp_parentMaxSize = size;
    if (status->aid == 0) {
        status->mp_maxSendSize = (u16)(size + 4);
        status->mp_sendSize = (u16)(size + 4);
    } else {
        status->mp_maxRecvSize = (u16)(size + 4);
        status->mp_recvSize = (u16)(size + 4);
    }
}
