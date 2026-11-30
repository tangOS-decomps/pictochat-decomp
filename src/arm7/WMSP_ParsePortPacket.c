// decomp: module=arm7 addr=0x022d5a64 name=WMSP_ParsePortPacket
// flags: -O4,s -noThumb
// Splits one received MP payload into its port chunks and posts each to the
// ARM9. Size is 0x204 with the two trailing pool words (table says 0x1fc).
#include "include/wm_sp_arm7.h"

void WMSP_ParsePortPacket(u16 aid, u32 a1, u16 *chunk, u32 len, void *ctx)
{
    WMStatus *status;
    u32 chunkLen;
    u32 seqNo;
    u16 *p;
    u16 hdr;
    u16 *portSeqNo;
    int hasDestBitmap;
    int hasSeqNo;
    u32 consumed;
    u32 port;
    struct { u16 *cur; u16 *pktSrc; int first; } L;
    u16 *pkt;
    u16 parentSize;
    u16 childSize;

    L.cur = chunk;
    status = wmspW.status;

    if (len == 0 || len > 0x204 || aid == status->aid ||
        aid >= 0x10 || (len & 1) != 0) {
        return;
    }

    portSeqNo = status->portSeqNo[aid];
    L.first = 1;

    while ((int)len > 0) {
        seqNo = 0xFFFF;
        if (L.first == 1) {
            p = (u16 *)&a1;
            L.first = 0;
        } else {
            p = L.cur;
            L.cur = p + 1;
            len -= 2;
        }
        hdr = *p;

        chunkLen = ((u32)hdr << 24) >> 23;
        if (chunkLen == 0) {
            chunkLen = 0x200;
        }
        hasDestBitmap = (hdr & 0x1000) != 0;
        hasSeqNo = (hdr & 0x800) != 0;

        consumed = chunkLen + (hasSeqNo ? 2 : 0) + (hasDestBitmap ? 2 : 0);
        len -= consumed;
        if ((int)len < 0) {
            return;
        }

        port = ((u32)(hdr & 0xf00) << 8) >> 16;
        L.pktSrc = L.cur;
        p = (u16 *)((u8 *)L.cur + chunkLen);
        L.cur = (u16 *)((u8 *)L.cur + consumed);

        if (hasSeqNo == 1) {
            seqNo = *p;
            p += 1;
            if ((portSeqNo[port & 7] & 1) != 0) {
                portSeqNo[port & 7] = seqNo << 1;
                goto notify;
            }
            seqNo = seqNo << 1;
            if ((u16)(portSeqNo[port & 7] - seqNo) < 0x100) {
                continue;
            }
            portSeqNo[port & 7] = seqNo;
        }

    notify:
        if (hasDestBitmap == 1) {
            if ((*p & (1 << status->aid)) == 0) {
                continue;
            }
        }
        if ((int)chunkLen > 0) {
            pkt = FUN_037d14bc();
            pkt[0] = 0x82;
            pkt[1] = 0;
            pkt[2] = 0x15;
            pkt[3] = port;
            *(void **)(pkt + 4) = ctx;
            *(u16 **)(pkt + 6) = L.pktSrc;
            pkt[8] = chunkLen;
            pkt[9] = aid;
            pkt[0x10] = status->aid;
            pkt[0xd] = seqNo;

            parentSize = status->mp_parentSize;
            childSize = status->mp_childSize;
            pkt[0x20] = status->aid == 0 ? parentSize : childSize;
            pkt[0x21] = status->aid == 0 ? childSize : parentSize;
            FUN_037d1464(pkt);
        }
    }
}
