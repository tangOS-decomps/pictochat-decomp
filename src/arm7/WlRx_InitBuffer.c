// decomp: module=arm7 addr=0x022c3a88 name=WlRx_InitBuffer
// flags: -O4,s -noThumb
typedef struct WlRxState {
    unsigned short f0;           /* +0x00 */
    unsigned short f2;
    unsigned short f4;           /* +0x04 */
} WlRxState;

typedef struct WlMacStatus {
    unsigned char pad0[0xc];
    unsigned short f0c;          /* +0x0c */
    unsigned char pad1[0x9a - 0xe];
    unsigned short rxBufFree;    /* +0x9a */
} WlMacStatus;

typedef struct WlWork {
    unsigned char pad0[0x344];
    WlMacStatus mac;             /* +0x344 */
    unsigned char pad1[0x4dc - 0x344 - sizeof(WlMacStatus)];
    WlRxState rx;                /* +0x4dc */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)
#define WL_REG(off) (*(volatile unsigned short *)(0x04808000 + (off)))
#define WL_RAM(off) (*(volatile unsigned short *)(0x04804000 + (off)))

extern void MultiStore_Int(unsigned int data, void *dest, unsigned int size);

// Lays out the RX ring in MAC RAM after a TX area whose size depends on the
// configured mode, and programs the W_RXBUF_* registers to match.
void WlRx_InitBuffer(void)
{
    WlWork *work = WL_WORK;
    WlMacStatus *mac = &work->mac;
    WlRxState *rx = &work->rx;
    unsigned int txSize;
    unsigned short rxStart;

    MultiStore_Int(0, rx, 0x50);
    WL_REG(0x30) = 0x8000;

    switch (WL_WORK->mac.f0c) {
    case 0:
        txSize = 0x794;
        break;
    case 1:
        txSize = 0x10c4;
        break;
    case 2:
        txSize = 0xbfc;
        break;
    case 3:
        txSize = 0x794;
        break;
    }

    WL_REG(0x50) = 0x04804000 + txSize;
    rxStart = txSize >> 1;
    WL_REG(0x56) = rxStart;
    WL_REG(0x52) = 0x5f60;
    WL_REG(0x5a) = rxStart;
    rx->f4 = rxStart;
    rx->f0 = 0xffff;
    mac->rxBufFree = 0x5f60 - 0x4000 - txSize;
    WL_REG(0x62) = 0x5f5e;
    WL_REG(0x30) = 0x8001;
    WL_REG(0x24c) = 0xffff;
    WL_REG(0x24e) = 0xffff;
    WL_RAM(0x1f70) = 0xffff;
    WL_RAM(0x1f72) = 0xffff;
    WL_RAM(0x1f7e) = 0xffff;
    WL_RAM(0x1f76) = 0xffff;
}
