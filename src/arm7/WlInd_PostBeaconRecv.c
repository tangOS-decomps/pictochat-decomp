// decomp: module=arm7 addr=0x022dbfb0 name=WlInd_PostBeaconRecv
// flags: -O4,s -noThumb

// Queues a "type 0x8d" indication for a received beacon: two status bytes
// and the source MAC from the receive descriptor, then the game info held at
// +0x3e0 (length +0x3e4). When bit 0 of +0x3e6 is set the game info is stored
// one byte in, so it is copied byte by byte from there; otherwise it is copied
// in one go with its length byte. On allocation failure it raises error bit 1
// and reports 0.

typedef struct RxDesc {
    char pad0[0xe];
    unsigned short f0e;             /* +0x0e */
    char pad10[2];
    unsigned short f12;             /* +0x12 */
    char pad14[0x1e - 0x14];
    unsigned short srcAdrs[3];      /* +0x1e */
} RxDesc;

typedef struct Ind {
    char pad[0xc];
    unsigned short type;            /* +0x0c */
    unsigned short len;             /* +0x0e */
    char pad10[6];
    unsigned short gameInfoLength;  /* +0x16 */
    char pad18[6];
    unsigned char f0e;              /* +0x1e */
    unsigned char f12;              /* +0x1f */
    char pad20[0x2e - 0x20];
    unsigned short srcAdrs[3];      /* +0x2e */
    char pad34[0x3c - 0x34];
    unsigned char gameInfo[1];      /* +0x3c */
} Ind;

typedef struct WlGameInfoParam {
    unsigned char pad[0x9c];
    unsigned char *buf;             /* +0x3e0 */
    unsigned short length;          /* +0x3e4 */
    unsigned short flags;           /* +0x3e6 */
} WlGameInfoParam;

extern void *FUN_037c58fc(void *heap, int size);   // alloc from block pool
extern void FUN_037c5de8(void *heap, void *block); // enqueue block
extern void FUN_037cb78c(const void *src, void *dst, unsigned int n);
extern void WlWork_RaiseError(int bits);
extern void WlMem_CopyMac(unsigned short *dst, const unsigned short *src);
extern void WlMem_WriteByte(unsigned char *dst, unsigned short value);
extern unsigned short WlMem_ReadByte(unsigned char *src);

int WlInd_PostBeaconRecv(RxDesc *rx)
{
    unsigned char *w = *(unsigned char **)0x0380fff4;
    WlGameInfoParam *p = (WlGameInfoParam *)(w + 0x344);
    Ind *c = (Ind *)FUN_037c58fc(w + 0x188, *(unsigned short *)(w + 0x3e4) + 0x3e);

    if (c == 0) {
        WlWork_RaiseError(1);
        return 0;
    }

    c->type = 0x8d;
    c->len = (p->length + 1) / 2 + 0x16;
    WlMem_WriteByte(&c->f12, rx->f12 & 0xff);
    WlMem_WriteByte(&c->f0e, rx->f0e & 0xff);
    WlMem_CopyMac(c->srcAdrs, rx->srcAdrs);
    c->gameInfoLength = p->length;
    if (c->gameInfoLength != 0) {
        if (p->flags & 1) {
            unsigned int i;
            unsigned char *src;
            unsigned char *dst = c->gameInfo;

            src = p->buf + 1;
            for (i = 0; i < c->gameInfoLength; i++) {
                WlMem_WriteByte(dst, WlMem_ReadByte(src));
                src++;
                dst++;
            }
        } else {
            FUN_037cb78c(p->buf, c->gameInfo, c->gameInfoLength + 1);
        }
    }
    FUN_037c5de8((char *)*(void **)0x0380fff4 + 0x188, c);
    return 1;
}
