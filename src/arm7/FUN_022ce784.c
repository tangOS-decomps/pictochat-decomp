// decomp: module=arm7 addr=0x022ce784 name=FUN_022ce784
// flags: -noThumb
#include "include/wm_sp_arm7.h"

void FUN_022ce784(void)
{
    WMStatus *status = wmspW.status;
    status->mp_sendSize = 0;
    status->mp_recvSize = 0;
    status->mp_parentSize = 0;
    status->mp_childSize = 0;
    status->mp_maxSendSize = 0;
    status->mp_maxRecvSize = 0;
    status->mp_parentMaxSize = 0;
    status->mp_childMaxSize = 0;
}
