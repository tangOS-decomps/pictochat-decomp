// decomp: module=arm7 addr=0x022d3244 name=WMSP_StartDCF
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Request handler: starts DCF (infrastructure-style) communication with the
// receive buffer from the request, split in two halves, and moves to
// WM_STATE_DCF_CHILD.
void WMSP_StartDCF(void *msg)
{
    u32 *req = (u32 *)msg;
    WMStatus *status = wmspW.status;
    u8 *recvBuf = (u8 *)req[1];
    u16 recvBufSize = (u16)req[2];
    u32 state = FUN_037cb520();
    u16 *reply;

    status->dcf_recvBuf[0] = recvBuf;
    status->dcf_recvBufSize = recvBufSize;
    status->dcf_recvBuf[1] = recvBuf + recvBufSize;
    status->dcf_recvBufSel = 0;
    status->dcf_sendData = NULL;
    status->dcf_sendSize = 0;
    status->dcf_sendFlag = FALSE;
    status->state = WM_STATE_DCF_CHILD;

    reply = FUN_037d14bc();
    reply[0] = 0x11;
    reply[1] = 0;
    reply[2] = 0xe;
    FUN_037d1464(reply);

    status->dcf_flag = TRUE;
    FUN_037cb534(state);
}
