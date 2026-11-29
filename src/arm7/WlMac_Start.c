// decomp: module=arm7 addr=0x022c1690 name=WlMac_Start
// flags: -O4,s -noThumb
// Matches only under 2.0/sp2p2..sp2p4 (the 64-bit beacon alignment), like the
// other WL/WM library code (GAMES.md pictochat.5).

// Resets the MAC, reseeds its random generator from W_RANDOM, then programs
// the interrupt, receive-filter and timer registers for the mode stored at
// work+0x350. Mode 1 rounds the microsecond counter up to the next beacon
// interval and arms the compare timer there before entering state 0x40; the
// other modes enter state 0x20.
#include "include/wl_work_arm7.h"
#include "include/nds/types.h"
#include "include/wl_mac_regs.h"

extern void WlMac_Reset(void);
extern void WlMac_SetState(u32 state);
extern void WlMac_WaitReady(void);
extern void WlRx_InitBuffer(void);
extern void WlTx_InitBuffer(void);
extern void FUN_00dd45a8(u32 seed, u32 b);
extern void FUN_00dd5d4c(void);
extern void FUN_00dde504(void);
extern void FUN_00dda9d8(void);
extern void FUN_00dd36f0(void);
extern void FUN_00dd3510(u32 a);
extern u64 _ll_udiv(u64 a, u64 b);

void WlMac_Start(void)
{
    WlMacState *mac = &WL_WORK->mac;
    WlMacCfg *cfg = &WL_WORK->cfg;
    u64 tsf;
    u16 *t;
    u32 period;

    WlMac_Reset();
    FUN_00dd45a8(W_RANDOM + (W_RANDOM << 8), W_RANDOM);

    mac->beaconFlags = 1;
    if (cfg->bit2 == 1)
        mac->beaconFlags |= 0x20;
    if (cfg->unk_18 != 0)
        mac->beaconFlags |= 0x10;
    mac->unk_12 = 0;

    W_WEP_CNT = 0x8000;
    W_POST_BEACON = 0xffff;
    W_AID_FULL = 0;
    W_AID_LOW = 0;
    W_POWER_TX = 0xf;

    FUN_00dd5d4c();
    FUN_00dde504();
    WlTx_InitBuffer();
    WlRx_InitBuffer();

    W_RXCNT = 0x8000;
    W_IF = 0xffff;
    W_RXSTAT_OVF_IE = 0x1fff;
    if (WL_WORK->features & 8)
        W_RXSTAT_INC_IE = 0x400;
    else
        W_RXSTAT_INC_IE = 0;
    W_TXSTATCNT = 0;
    W_X_00A = 0;

    switch (mac->mode) {
    case 0:
        W_IE = 0x3f;
        W_RXFILTER = 0xffff;
        W_RXFILTER2 = 8;
        W_TXSTATCNT = 0;
        W_X_00A = 0;
        W_US_COUNTCNT = 0;
        W_MODE_RST = 1;
        break;
    case 1:
        t = (u16 *)&tsf;
        W_IE = 0x703f;
        W_RXSTAT_OVF_IE = 0x1fff;
        W_RXFILTER = 0x301;
        W_RXFILTER2 = 0xd;
        W_TXSTATCNT = 0xe000;
        W_MODE_RST = 1;
        t[0] = W_US_COUNT0;
        t[1] = W_US_COUNT1;
        t[2] = W_US_COUNT2;
        t[3] = W_US_COUNT3;
        period = mac->beaconPeriod << 10;
        tsf = tsf / period + 1;
        tsf *= period;
        W_US_COMPARE3 = t[3];
        W_US_COMPARE2 = t[2];
        W_US_COMPARE1 = t[1];
        W_US_COMPARE0 = t[0] | 1;
        W_US_COUNTCNT = 1;
        W_US_COMPARECNT = 1;
        WlMac_SetState(0x40);
        FUN_00dda9d8();
        W_TXREQ_SET = 2;
        break;
    case 2:
        W_IE = 0xe0bf;
        if (WL_WORK->features & 0x20) {
            W_IE |= 0x40;
            W_RXSTAT_INC_IE |= 0x68;
        }
        if (mac->bssid[0] & 1)
            W_RXFILTER = 0x581;
        else
            W_RXFILTER = 0x181;
        W_RXFILTER2 = 0xb;
        W_MODE_RST = 1;
        W_US_COUNTCNT = 1;
        W_US_COMPARECNT = 1;
        WlMac_SetState(0x20);
        break;
    case 3:
        W_IF = 0xffff;
        W_IE = 0xc03f;
        if (mac->bssid[0] & 1)
            W_RXFILTER = 0x401;
        else
            W_RXFILTER = 1;
        W_RXFILTER2 = 0xb;
        W_MODE_RST = 1;
        W_US_COUNTCNT = 1;
        W_US_COMPARECNT = 1;
        W_POWER_048 = 0;
        WlMac_SetState(0x20);
        break;
    case 4:
        W_IE = 0;
        W_RXSTAT_OVF_IE = 0;
        W_MODE_RST = 1;
        WlMac_SetState(0x20);
        break;
    }

    W_POWER_048 = 0;
    FUN_00dd36f0();
    W_TXREQ_SET = 2;
    if (mac->powerMgtMode == 1)
        FUN_00dd3510(2); /* the ROM passes the 2 still in r0 */
    WlMac_WaitReady();
}
