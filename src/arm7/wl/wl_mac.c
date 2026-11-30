// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"
#include "include/nds/types.h"
#include "include/wl_mac_regs.h"
#include "include/nitro/os/alarm.h"

// Matches only under 2.0/sp2p2..sp2p4 (the 64-bit beacon alignment), like the
// other WL/WM library code (GAMES.md pictochat.5).

// Resets the MAC, reseeds its random generator from W_RANDOM, then programs
// the interrupt, receive-filter and timer registers for the mode stored at
// work+0x350. Mode 1 rounds the microsecond counter up to the next beacon
// interval and arms the compare timer there before entering state 0x40; the
// other modes enter state 0x20.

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

// NOTE: verify with --size 0xa0, not the nominal 0x90 - the stated size
// excludes this function's own trailing 4-word literal pool.
//
// Full reset of the ARM7 wireless block: cancels the first two alarms of the
// state block (+0x608 and +0x634), drops back to media mode
// 0x20, clears the software state at +0x3e8 / +0x356, wipes the 0x0480800x
// control registers, optionally runs the mode-1 teardown hook, arms the two
// 0x048080ac match registers with 0xffff and restarts the driver.

typedef struct Ctx {
    unsigned char pad[8];
    unsigned short mode;    /* +0x34c */
    unsigned char pad2[2];
    unsigned short flag;    /* +0x350 */
    unsigned char pad3[4];
    unsigned short f12;     /* +0x356 */
    unsigned char pad4[0x90];
    unsigned short fa4;     /* +0x3e8 */
} Ctx;

extern void WlMac_SetState(unsigned int mode);
extern void func_00ddaa18(void);
extern void func_00dda744(void);
extern void func_00dd25a0(void);

void WlMac_Reset(void)
{
    WlWork *work = WL_WORK;
    Ctx *ctx = (Ctx *)((u8 *)work + 0x344);

    OS_CancelAlarm(&work->alarm[0]);
    OS_CancelAlarm(&WL_WORK->alarm[1]);
    WlMac_SetState(0x20);

    ctx->fa4 = 0;
    ctx->f12 = 0;

    *(volatile unsigned short *)0x04808012 = 0;
    *(volatile unsigned short *)0x04808004 = 0;
    *(volatile unsigned short *)0x048080ea = 0;
    *(volatile unsigned short *)0x048080e8 = 0;
    *(volatile unsigned short *)0x04808008 = 0;
    *(volatile unsigned short *)0x0480800a = 0;

    if (ctx->flag == 1) {
        func_00ddaa18();
    }

    *(volatile unsigned short *)0x048080ac = 0xffff;
    *(volatile unsigned short *)0x048080b4 = 0xffff;

    func_00dda744();
    func_00dd25a0();
}

// NOTE: verify with --size 0xa4, not the nominal 0x98 - the stated size
// excludes this function's own trailing 3-word literal pool.

// Sets the ARM7 "media mode" state stored at +0x34c of the ARM7 state
// block, running the necessary enter/leave hooks. A no-op if the requested
// mode already matches the current one. Leaving mode 0x40 tears it down via
// OS_CancelAlarm; entering mode 0 starts a driver via FUN_00dd3550; entering
// mode 0x10 clears a hardware register and (re)inits via WlMac_Reset;
// entering mode 0x40 optionally flushes a pending write (state +0x350 == 2)
// then logs a fixed-size event via FUN_00dd4218.

extern void FUN_00dd3550(void);
extern void FUN_00dd35d8(void);
extern void FUN_00dd373c(void);
extern void FUN_00dd4218(int a, void *b);

void WlMac_SetState(unsigned int mode)
{
    WlWork *work = WL_WORK;
    Ctx *ctx = (Ctx *)((u8 *)work + 0x344);

    if (ctx->mode != mode) {
        if (ctx->mode == 0x40) {
            OS_CancelAlarm(&work->alarm[1]);
        }
        switch (mode) {
        case 0:
            FUN_00dd3550();
            break;
        case 0x10:
            *(volatile unsigned short *)0x04808040 = 0;
            WlMac_Reset();
            FUN_00dd35d8();
            break;
        case 0x40:
            if (ctx->flag == 2) {
                FUN_00dd373c();
            }
            FUN_00dd4218(0x64, (void *)0x0230bd4c);
            break;
        }
        ctx->mode = (unsigned short)mode;
    }
}
