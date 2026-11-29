// decomp: module=arm7 addr=0x022c31f0 name=WlRx_DrainBuffer
// flags: -O4,s -noThumb

// Reads every frame the MAC has written to its RX ring since the last call.
// Each one is copied into a block with WlRx_AllocFrame and sorted by the RX
// header's frame type: fragments, management, data and PS-Poll frames are
// moved to their lists and the task for them is woken; MP command, reply and
// ack frames go to their handlers. Blocks nobody kept are freed, and with
// feature bit 0 set the consumed ring words are overwritten with 0xffff.

#include "include/wl_mac_regs.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WlFrameCtrl {
    u16 rest : 10;
    u16 moreFrag : 1;
    u16 rest2 : 5;
} WlFrameCtrl;

typedef struct WlSeqCtrl {
    u16 fragNum : 4;
    u16 seqNum : 12;
} WlSeqCtrl;

/* What WlRx_AllocFrame returns: 8 bytes of list header, then the 12-byte RX
   header copied from MAC RAM, then the 802.11 frame. */
typedef struct WlRxFrame {
    unsigned char pad[8];
    u16 rxFlags;            /* +0x08 RX header +0x0 */
    unsigned char pad1[0xa];
    union {
        u16 raw;
        WlFrameCtrl bits;
    } fc;                   /* +0x14 frame control */
    unsigned char pad2[0x14];
    WlSeqCtrl seq;          /* +0x2a sequence control */
} WlRxFrame;

typedef struct WlRxState {
    unsigned char pad[2];
    u16 wepErrors;          /* work+0x4de */
    u16 readEnd;            /* work+0x4e0 */
} WlRxState;

typedef struct WlWork {
    unsigned char pad[0x188];
    unsigned char freeList[0x1c4 - 0x188];  /* +0x188 */
    unsigned char mgmtList[0x1dc - 0x1c4];  /* +0x1c4 */
    unsigned char dataList[0x1e8 - 0x1dc];  /* +0x1dc */
    unsigned char fragList[0x354 - 0x1e8];  /* +0x1e8 */
    u16 unk_354;            /* +0x354 */
    unsigned char pad1[0x3de - 0x356];
    u16 rxBufLen;           /* +0x3de */
    unsigned char pad2[0x5ac - 0x3e0];
    u32 mpCmdCount;         /* +0x5ac */
    u32 mpReplyCount;       /* +0x5b0 */
    unsigned char pad3[0x690 - 0x5b4];
    u16 features;           /* +0x690 */
} WlWork;

#define WL_WORK             (*(WlWork **)0x0380fff4)
#define W_POWERSTATE        WL_MAC_REG(0x03c)
#define W_RXBUF_READCSR     WL_MAC_REG(0x05a)
#define WL_MAC_RAM          0x04804000
#define WL_MAC_RAM_END      0x04805f60

extern void FUN_00dd3a08(void);
extern u32 WlRx_WrapAddr(u32 addr);
extern WlRxFrame *WlRx_AllocFrame(void *src, u32 len);
extern void FUN_00dd48a8(int event);
extern int BufList_Move(void *from, void *to, void *node);
extern int BufList_Free(void *list, void *node);
extern void WlTask_Add(int cls, int id);
extern void FUN_00ddc07c(WlRxFrame *frame);
extern void FUN_00ddbdfc(WlRxFrame *frame);
extern int FUN_00ddbc80(WlRxFrame *frame);
extern int FUN_00ddbfa8(WlRxFrame *frame);

void WlRx_DrainBuffer(void)
{
    WlWork *work = WL_WORK;
    WlRxState *rx = (WlRxState *)((u8 *)work + 0x4dc);
    u32 pos;
    u32 hdr;
    u32 next;
    WlRxFrame *frame;
    int release;
    u32 i;

    for (;;) {
        pos = W_RXBUF_READCSR;
        if (pos == rx->readEnd)
            return;
        if (pos >= 0x8c6)
            FUN_00dd3a08();
        pos <<= 1;
        hdr = WL_MAC_RAM + pos;
        next = *(u16 *)WlRx_WrapAddr(hdr + 2);
        if (*(u16 *)(WL_MAC_RAM + pos) == 0xffff) {
            W_RXBUF_READCSR = next;
            continue;
        }
        frame = WlRx_AllocFrame((void *)hdr, *(u16 *)WlRx_WrapAddr(hdr + 8));
        W_RXBUF_READCSR = next;
        if (frame == 0) {
            if ((*(u16 *)hdr & 0xf) == 0xc)
                FUN_00dd48a8(0x10);
            else
                FUN_00dd48a8(8);
            continue;
        }
        if (WL_WORK->features & 8) {
            if (frame->fc.raw & 0x4000)
                rx->wepErrors = 0;
        }
        release = 1;
        if (frame->rxFlags & 0x200) {
            if (frame->fc.bits.moreFrag == 1 || frame->seq.fragNum != 0) {
                release = 0;
                BufList_Move(work->freeList, work->fragList, (u8 *)frame - 0x10);
                WlTask_Add(2, 9);
            }
        } else {
            switch (frame->rxFlags & 0xf) {
            case 8:
                if ((frame->fc.raw & 0xf) == 8) {
                    release = 0;
                    BufList_Move(work->freeList, work->mgmtList, (u8 *)frame - 0x10);
                    WlTask_Add(2, 6);
                }
                break;
            case 1:
                if (frame->fc.raw == 0x80)
                    FUN_00ddc07c(frame);
                break;
            case 0:
                if ((frame->fc.raw & 0xf) == 0) {
                    release = 0;
                    BufList_Move(work->freeList, work->dataList, (u8 *)frame - 0x10);
                    WlTask_Add(1, 7);
                }
                break;
            case 5:
                if ((frame->fc.raw & 0xe7ff) == 0xa4) {
                    release = 0;
                    BufList_Move(work->freeList, work->dataList, (u8 *)frame - 0x10);
                    WlTask_Add(1, 7);
                }
                break;
            case 14:
            case 15:
                if ((frame->fc.raw & 0xe7bf) == 0x118)
                    FUN_00ddbdfc(frame);
                break;
            case 12:
                if ((frame->fc.raw & 0xe7ff) == 0x228) {
                    if (WL_WORK->unk_354 == 0)
                        W_POWERSTATE = release;
                    WL_WORK->mpCmdCount++;
                    release = FUN_00ddbc80(frame);
                }
                break;
            case 13:
                if ((frame->fc.raw & 0xe7ff) == 0x218) {
                    WL_WORK->mpReplyCount++;
                    release = FUN_00ddbfa8(frame);
                }
                break;
            }
        }
        if (release)
            BufList_Free(work->freeList, (u8 *)frame - 0x10);
        if (WL_WORK->features & 1) {
            for (i = 0; i < 7; i++) {
                if (hdr >= WL_MAC_RAM_END)
                    hdr -= WL_WORK->rxBufLen;
                *(u16 *)hdr = 0xffff;
                hdr += 2;
            }
        }
    }
}
