// decomp: module=arm7 addr=0x022c3768 name=WlTx_InitBuffer
// flags: -O4,s -noThumb

// Clears the TX slot table at work+0x42c and lays the slots' frame buffers
// out in MAC RAM for the current mode, writing a guard pair below each
// buffer. Called from WlMac_Start right before WlRx_InitBuffer.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WlTxSlot {
    u16 active;
    unsigned char pad[6];
    u32 macAddr;            /* +0x08, frame buffer in MAC RAM */
    u32 unk_c;
    const void *desc;       /* +0x10 */
} WlTxSlot;

typedef struct WlTxState {
    WlTxSlot slot[7];       /* work+0x42c */
    unsigned char pad[0xa2 - 0x8c];
    u16 unk_a2;
    u16 unk_a4;
    unsigned char pad2[0xb0 - 0xa6];
} WlTxState;

typedef struct WlMacCfg {
    unsigned char pad[0x18];
    u16 unk_18;             /* work+0x334 */
} WlMacCfg;

typedef struct WlMacState {
    unsigned char pad[0xc];
    u16 mode;               /* work+0x350 */
    unsigned char pad2[0x8a - 0xe];
    u16 txReqMask;          /* work+0x3ce */
} WlMacState;

typedef struct WlWork {
    unsigned char pad[0x42c];
    WlTxState tx;
} WlWork;

#define WL_WORK         (*(WlWork **)0x0380fff4)
#define W_TXREQ_SET     (*(volatile u16 *)0x048080ae)

/* Two guard halfwords written just below a MAC RAM buffer. */
#define WL_GUARD(addr)  (*(volatile u16 *)((addr) - 4) = 0xb6b8, *(volatile u16 *)((addr) - 2) = 0x1d46)

extern void MIi_CpuClear32(u32 data, void *dest, u32 size);
extern const u8 G_023115c8[];
extern const u8 G_02311744[];
extern const u8 G_02311c10[];
extern const u8 G_02311c78[];
extern void FUN_00ddaa40(void);

void WlTx_InitBuffer(void)
{
    WlWork *work = WL_WORK;
    WlTxState *tx = &work->tx;
    WlMacState *mac = (WlMacState *)((u8 *)work + 0x344);
    WlMacCfg *cfg = (WlMacCfg *)((u8 *)work + 0x31c);

    MIi_CpuClear32(0, tx, sizeof(WlTxState));
    work->tx.slot[0].active = 0;
    tx->slot[0].unk_c = 0;
    tx->slot[1].active = 0;
    tx->slot[1].unk_c = 0;
    tx->slot[2].active = 0;
    tx->slot[2].unk_c = 0;
    tx->unk_a2 = 0xffff;
    tx->unk_a4 = 0xffff;

    switch (mac->mode) {
    case 0:
        tx->slot[0].macAddr = 0x04804170;
        tx->slot[1].macAddr = 0x04804028;
        tx->slot[2].macAddr = 0x04804000;
        tx->slot[0].desc = G_023115c8;
        tx->slot[1].desc = G_02311744;
        tx->slot[2].desc = G_02311c10;
        WL_GUARD(0x04804028);
        WL_GUARD(0x04804170);
        WL_GUARD(0x04804794);
        mac->txReqMask = 8;
        W_TXREQ_SET = 1;
        break;
    case 1:
        tx->slot[0].macAddr = 0x04804aa0;
        tx->slot[1].macAddr = 0x04804958;
        tx->slot[2].macAddr = 0x04804334;
        tx->slot[0].desc = G_023115c8;
        tx->slot[1].desc = G_02311744;
        tx->slot[2].desc = G_02311c78;
        tx->slot[6].macAddr = 0x04804238;
        tx->slot[3].macAddr = 0x04804000;
        WL_GUARD(0x04804238);
        WL_GUARD(0x04804334);
        WL_GUARD(0x04804958);
        WL_GUARD(0x04804aa0);
        WL_GUARD(0x048050c4);
        mac->txReqMask = 0x208;
        tx->slot[6].macAddr = 0x04804238;
        FUN_00ddaa40();
        break;
    case 2:
        tx->slot[0].macAddr = 0x048045d8;
        tx->slot[1].macAddr = 0x04804490;
        tx->slot[2].macAddr = 0x04804468;
        tx->slot[0].desc = G_023115c8;
        tx->slot[1].desc = G_02311744;
        tx->slot[2].desc = G_02311c10;
        tx->slot[4].macAddr = 0x04804000;
        tx->slot[5].macAddr = 0x04804234;
        WL_GUARD(0x04804234);
        WL_GUARD(0x04804468);
        WL_GUARD(0x04804490);
        WL_GUARD(0x048045d8);
        WL_GUARD(0x04804bfc);
        mac->txReqMask = 0x108;
        W_TXREQ_SET = 0xd;
        break;
    case 3:
        tx->slot[0].macAddr = 0x04804170;
        tx->slot[1].macAddr = 0x04804028;
        tx->slot[2].macAddr = 0x04804000;
        tx->slot[0].desc = G_023115c8;
        tx->slot[1].desc = G_02311744;
        tx->slot[2].desc = G_02311c10;
        WL_GUARD(0x04804028);
        WL_GUARD(0x04804170);
        WL_GUARD(0x04804794);
        mac->txReqMask = 0x108;
        W_TXREQ_SET = 0xd;
        break;
    }

    if (cfg->unk_18 != 0)
        mac->txReqMask |= 0x4000;
}
