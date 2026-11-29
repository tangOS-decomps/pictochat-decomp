// decomp: module=arm7 addr=0x022c2bd0 name=WlIntr_RxStart
// flags: -O4,s -noThumb

// RX-start interrupt (W_IF bit 6). While no reply is pending it peeks at the
// frame being received: a multiplay poll (frame control 0x228) from our BSSID
// whose AID bitmap does not include us gets the TX reply buffer cut off at
// once. The extra block scope around `start` is what gives it the ROM's
// register.
#include "include/wl_mac_regs.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WlTxState {
    unsigned char pad[0xa4];
    u16 pendingReply;       /* work+0x4d0 */
} WlTxState;

typedef struct WlMacState {
    unsigned char pad[0x64];
    u16 bssid[3];           /* work+0x3a8 */
    unsigned char pad2[0x9a - 0x6a];
    u16 rxBufLen;           /* work+0x3de */
    unsigned char pad3[0xbe - 0x9c];
    u16 rxStartHits;        /* work+0x402 */
} WlMacState;

typedef struct WlWork {
    unsigned char pad[0x690];
    u16 features;
} WlWork;

#define WL_WORK             (*(WlWork **)0x0380fff4)
#define W_RXBUF_BEGIN       WL_MAC_REG(0x050)
#define W_RXBUF_WRCSR       WL_MAC_REG(0x054)
#define W_TXBUF_REPLY1      WL_MAC_REG(0x094)
#define W_TXBUF_REPLY2      WL_MAC_REG(0x098)
#define W_RF_PINS           WL_MAC_REG(0x19c)
#define W_X_228             WL_MAC_REG(0x228)
#define W_IF_SET            WL_MAC_REG(0x244)
#define W_RXTX_ADDR         WL_MAC_REG(0x268)

extern u32 WlRx_WrapAddr(u32 addr);

void WlIntr_RxStart(void)
{
    u8 *work = (u8 *)WL_WORK;
    WlMacState *mac;
    WlTxState *tx;
    u16 *p;
    u16 wr;
    u16 dist;
    u32 i;
    u16 reply;
    u16 saved;

    W_IF = 0x40;
    mac = (WlMacState *)(work + 0x344);
    tx = (WlTxState *)(work + 0x42c);
    if (!(WL_WORK->features & 0x20))
        return;

    if (tx->pendingReply != 0xffff || (W_RF_PINS & 3) != 3)
        return;
    if (W_RXTX_ADDR < (int)(((u32)W_RXBUF_BEGIN >> 1) & 0xfff))
        return;

    wr = W_RXBUF_WRCSR;
    p = (u16 *)WlRx_WrapAddr((u32)((u16 *)(0x04804000 + wr * 2) + 4));
    p = (u16 *)WlRx_WrapAddr((u32)(p + 2));
    if ((*p & 0xe7ff) != 0x228)
        return;
    p = (u16 *)WlRx_WrapAddr((u32)(p + 1));

    {
        u32 start;

        /* Timeouts below are measured from here, modulo 0x10000. */
        start = W_US_COUNT0 - 0x10000;
        for (;;) {
            dist = W_RXTX_ADDR - wr;
            if (dist & 0x8000)
                dist += (u32)mac->rxBufLen >> 1;
            if (dist > 0xe)
                break;
            if ((u16)(W_US_COUNT0 - start) > 0x40)
                goto end;
        }

        p += 4;
        for (i = 0; i < 3; i++) {
            p = (u16 *)WlRx_WrapAddr((u32)p);
            if (*p++ != mac->bssid[i])
                return;
        }
        p = (u16 *)WlRx_WrapAddr((u32)(p + 5));

        for (;;) {
            dist = W_RXTX_ADDR - wr;
            if (dist & 0x8000)
                dist += (u32)mac->rxBufLen >> 1;
            if (dist > 0x14)
                break;
            if ((u16)(W_US_COUNT0 - start) > 0x70)
                goto end;
        }

        if (*p & (1 << W_AID_LOW))
            return;

        tx->pendingReply = W_TXBUF_REPLY2;
        W_TXBUF_RESET = 0x40;
        mac->rxStartHits++;
        while ((W_RF_PINS & 3) == 3) {
        }
        W_IF_SET |= 0x40;
        W_IF_SET &= ~0x40;
        W_X_228 = 8;
        W_X_228 = 0;

        tx = (WlTxState *)((u8 *)WL_WORK + 0x42c);
        reply = tx->pendingReply;
        if (reply != 0xffff) {
            saved = W_TXBUF_REPLY1;
            W_TXBUF_REPLY1 = reply;
            W_RXCNT |= 0x80;
            W_TXBUF_REPLY1 = saved;
            tx->pendingReply = 0xffff;
        }
    }
end:
    ;
}
