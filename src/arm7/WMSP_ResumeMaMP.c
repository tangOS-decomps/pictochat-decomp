// decomp: module=arm7 addr=0x022d531c name=WMSP_ResumeMaMP
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

// Re-sends the parent's MP frame (no new send data) to the children still
// connected in `pollBitmap`; the full frame is built by WMSP_SendMaMP
// (0x022d4968). If the receive buffer cannot hold the replies the attempt is
// abandoned with error 2; otherwise the extra IE block is added when either
// mp_count or mp_limitCount is 1 and the WM header gets bit 15 to match.

extern int FUN_022d5310(int mask);
extern int FUN_022d5c68(int a, int b, int mask, int d);
extern void WlReq_MaMp(void *buf, int kind, int a, int b,
                         u16 mask, int extra, int beacon,
                         int pad, u16 caps, int tail);

void WMSP_ResumeMaMP(int pollBitmap)
{
    u8 buf[0x200];
    int mask;
    u16 beacon;
    int wmHeader;
    WMStatus *status;
    int size;
    int extra;

    status = wmspW.status;
    FUN_037cb534(FUN_037cb520());
    mask = pollBitmap & status->child_bitmap;
    size = status->mp_recvSize;
    beacon = *(vu16 *)0x048080f8;
    wmHeader = status->mp_prevWmHeader;
    if (status->mp_recvBufSize <
        ((((size + 0xc) * FUN_022d5310(mask)) + 0x29) & ~0x1f)) {
        FUN_037c9c2c(2);
        FUN_022cfa90();
        return;
    }
    if (status->mp_count == 1 || status->mp_limitCount == 1) {
        extra = FUN_022d5c68(status->mp_prevDataLength,
                             status->mp_prevTxop,
                             mask,
                             status->mp_parentVCount);
        wmHeader |= 0x8000;
    } else {
        wmHeader &= ~0x8000;
        extra = 0;
    }
    WlReq_MaMp(buf, 0x800c, 0, 0,
                 (u16)mask, extra, beacon, 0,
                 (u16)wmHeader, 0);
}
