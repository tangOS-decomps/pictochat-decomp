// decomp: module=arm7 addr=0x022c3768 name=WlTx_InitBuffer
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"
#include "include/nds/types.h"
#include "include/nitro/mi/memory.h"

// Clears the TX slot table at work+0x42c and lays the slots' frame buffers
// out in MAC RAM for the current mode, writing a guard pair below each
// buffer. Called from WlMac_Start right before WlRx_InitBuffer.

#define W_TXREQ_SET     (*(volatile u16 *)0x048080ae)

/* Two guard halfwords written just below a MAC RAM buffer. */
#define WL_GUARD(addr)  (*(volatile u16 *)((addr) - 4) = 0xb6b8, *(volatile u16 *)((addr) - 2) = 0x1d46)

// The done handlers of TX slots 0..2. They sit in code that has not been
// split into functions yet, so they are declared by address.
extern const u8 G_023115c8[];
extern const u8 G_02311744[];
extern const u8 G_02311c10[];
extern const u8 G_02311c78[];
extern void FUN_00ddaa40(void);

void WlTx_InitBuffer(void)
{
    WlWork *work = WL_WORK;
    WlTxState *tx = &work->tx;
    WlMacState *mac = &work->mac;
    WlMacCfg *cfg = &work->cfg;

    MIi_CpuClear32(0, tx, sizeof(WlTxState));
    work->tx.slot[0].active = 0;
    tx->slot[0].frame = 0;
    tx->slot[1].active = 0;
    tx->slot[1].frame = 0;
    tx->slot[2].active = 0;
    tx->slot[2].frame = 0;
    tx->unk_a2 = 0xffff;
    tx->pendingReply = 0xffff;

    switch (mac->mode) {
    case 0:
        tx->slot[0].macFrame = (WlTxHeader *)0x04804170;
        tx->slot[1].macFrame = (WlTxHeader *)0x04804028;
        tx->slot[2].macFrame = (WlTxHeader *)0x04804000;
        tx->slot[0].done = (WlTxDoneFunc)G_023115c8;
        tx->slot[1].done = (WlTxDoneFunc)G_02311744;
        tx->slot[2].done = (WlTxDoneFunc)G_02311c10;
        WL_GUARD(0x04804028);
        WL_GUARD(0x04804170);
        WL_GUARD(0x04804794);
        mac->txReqMask = 8;
        W_TXREQ_SET = 1;
        break;
    case 1:
        tx->slot[0].macFrame = (WlTxHeader *)0x04804aa0;
        tx->slot[1].macFrame = (WlTxHeader *)0x04804958;
        tx->slot[2].macFrame = (WlTxHeader *)0x04804334;
        tx->slot[0].done = (WlTxDoneFunc)G_023115c8;
        tx->slot[1].done = (WlTxDoneFunc)G_02311744;
        tx->slot[2].done = (WlTxDoneFunc)G_02311c78;
        tx->slot[6].macFrame = (WlTxHeader *)0x04804238;
        tx->slot[3].macFrame = (WlTxHeader *)0x04804000;
        WL_GUARD(0x04804238);
        WL_GUARD(0x04804334);
        WL_GUARD(0x04804958);
        WL_GUARD(0x04804aa0);
        WL_GUARD(0x048050c4);
        mac->txReqMask = 0x208;
        tx->slot[6].macFrame = (WlTxHeader *)0x04804238;
        FUN_00ddaa40();
        break;
    case 2:
        tx->slot[0].macFrame = (WlTxHeader *)0x048045d8;
        tx->slot[1].macFrame = (WlTxHeader *)0x04804490;
        tx->slot[2].macFrame = (WlTxHeader *)0x04804468;
        tx->slot[0].done = (WlTxDoneFunc)G_023115c8;
        tx->slot[1].done = (WlTxDoneFunc)G_02311744;
        tx->slot[2].done = (WlTxDoneFunc)G_02311c10;
        tx->slot[4].macFrame = (WlTxHeader *)0x04804000;
        tx->slot[5].macFrame = (WlTxHeader *)0x04804234;
        WL_GUARD(0x04804234);
        WL_GUARD(0x04804468);
        WL_GUARD(0x04804490);
        WL_GUARD(0x048045d8);
        WL_GUARD(0x04804bfc);
        mac->txReqMask = 0x108;
        W_TXREQ_SET = 0xd;
        break;
    case 3:
        tx->slot[0].macFrame = (WlTxHeader *)0x04804170;
        tx->slot[1].macFrame = (WlTxHeader *)0x04804028;
        tx->slot[2].macFrame = (WlTxHeader *)0x04804000;
        tx->slot[0].done = (WlTxDoneFunc)G_023115c8;
        tx->slot[1].done = (WlTxDoneFunc)G_02311744;
        tx->slot[2].done = (WlTxDoneFunc)G_02311c10;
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
