// decomp: module=arm7 addr=0x022de130 name=WlTx_CopyFrameToMac
// flags: -O4,s -noThumb
//
// Copies a TX frame into its MAC RAM buffer. A protected frame (frame control
// bit 14) also gets a random WEP IV and the key id; flags at work+0x690 can
// zero the ICV slot or plant a fixed FCS for testing.

typedef struct WlTxFrame {
    unsigned char pad0[0xc];
    unsigned short unk_0c;          /* +0x0c */
    unsigned char pad1[8];
    unsigned short bodyLength;      /* +0x16 */
    unsigned char header[0xa];      /* +0x18 */
    unsigned short frameLength;     /* +0x22 */
    unsigned short frameCtrl;       /* +0x24 */
    unsigned char pad2[0x16];
    void *body;                     /* +0x3c */
} WlTxFrame;

typedef struct WlTxBuf {
    unsigned char pad0[0xc];
    unsigned char data[0x18];       /* +0x0c */
    unsigned short wepIv;           /* +0x24 */
    unsigned short wepKey;          /* +0x26 */
} WlTxBuf;

typedef struct WlWork {
    unsigned char pad0[0x336];
    unsigned short wepKeyId;        /* +0x336 */
    unsigned char pad1[0x18];
    unsigned short mode;            /* +0x350 */
    unsigned char pad2[0x33e];
    unsigned short debugFlags;      /* +0x690 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)
#define REG_W_RANDOM (*(volatile unsigned short *)0x04808044)

extern void WlWork_UpdateCounters(void);
extern void WlRx_CopyWepFrame(WlTxBuf *dst, void *header, void *body, unsigned int length);
extern void WlMem_Copy16(WlTxBuf *dst, void *header, unsigned int length);
extern void WlRx_CopyFrame(WlTxBuf *dst, void *header, void *body, unsigned int length);

void WlTx_CopyFrameToMac(WlTxBuf *dst, WlTxFrame *frame)
{
    if (frame->frameCtrl & 0x4000) {
        unsigned short *pad;

        if (WL_WORK->mode == 3) {
            WlWork_UpdateCounters();
        }
        if (frame->unk_0c == 0xffff) {
            WlRx_CopyWepFrame(dst, frame->header, &frame->body, frame->bodyLength);
        } else {
            WlRx_CopyWepFrame(dst, frame->header, frame->body, frame->bodyLength);
        }
        dst->wepIv = REG_W_RANDOM + (REG_W_RANDOM << 8);
        dst->wepKey = (REG_W_RANDOM & 0xff) | (WL_WORK->wepKeyId << 14);
        if (WL_WORK->debugFlags & 8) {
            pad = (unsigned short *)(((unsigned int)(dst->data + frame->frameLength) - 7) & ~1);
            pad[0] = 0;
            pad[1] = 0;
        }
    } else {
        if (frame->unk_0c == 0xffff) {
            WlMem_Copy16(dst, frame->header, frame->bodyLength + 0x24);
        } else {
            WlRx_CopyFrame(dst, frame->header, frame->body, frame->bodyLength);
        }
    }
    if (WL_WORK->debugFlags & 4) {
        unsigned short *fcs = (unsigned short *)(((unsigned int)(dst->data + frame->frameLength) - 1) & ~3);

        fcs[0] = 0xb6b8;
        fcs[1] = 0x1d46;
    }
}
