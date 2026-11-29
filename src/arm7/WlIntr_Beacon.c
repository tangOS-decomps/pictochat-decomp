// decomp: module=arm7 addr=0x022c1ce4 name=WlIntr_Beacon
// flags: -O4,s -noThumb

// Beacon-timeslot interrupt (W_IF bit 14). In mode 1 it stamps the outgoing
// beacon frame, re-arms the post-beacon timer and decides whether the TX
// slots must be flushed; in modes 2 and 3 it updates the power-save state,
// counts down the two beacon-interval counters and restarts any of the two
// TX slots that are ready.
#include "include/wl_mac_regs.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct WlMacCfg {
    unsigned char pad[0x20];
    u16 beaconAdjust;       /* work+0x33c */
} WlMacCfg;

typedef struct WlMacState {
    unsigned char pad[8];
    u16 state;              /* work+0x34c */
    unsigned char pad1[2];
    u16 mode;               /* work+0x350 */
    u16 unk_e;              /* work+0x352 */
    unsigned char pad2[2];
    u16 unk_12;             /* work+0x356 */
    u16 unk_14;             /* work+0x358 */
    unsigned char pad3[4];
    u16 unk_1a;             /* work+0x35e */
    unsigned char pad4[0x70 - 0x1c];
    u16 unk_70;             /* work+0x3b4 */
    u16 unk_72;             /* work+0x3b6 */
    u16 unk_74;             /* work+0x3b8 */
    u16 unk_76;             /* work+0x3ba */
    unsigned char pad5[0x96 - 0x78];
    u16 unk_96;             /* work+0x3da */
} WlMacState;

typedef struct WlTxObj {
    unsigned char pad[8];
    u16 unk_8;
} WlTxObj;

typedef struct WlTxSlot {
    u16 active;
    unsigned char pad[6];
    u16 *status;            /* +0x8 */
    WlTxObj *obj;           /* +0xc */
    unsigned char pad2[4];
} WlTxSlot;

typedef struct WlTxState {
    WlTxSlot slot[2];       /* work+0x42c */
    unsigned char pad[0x80 - 0x28];
    u8 *beacon;             /* work+0x4ac */
    unsigned char pad2[8];
    u32 flags;              /* work+0x4b8 */
    unsigned char pad3[0xae - 0x90];
    u16 unk_ae;             /* work+0x4da */
} WlTxState;

typedef struct WlWork {
    unsigned char pad[0x52e];
    u16 unk_52e;
    u16 unk_530;
    u16 unk_532;
} WlWork;

#define WL_WORK         (*(WlWork **)0x0380fff4)
#define WL_SHARED_STAMP (*(volatile u16 *)0x0380fff0)
#define W_TXBUSY        WL_MAC_REG(0x0b6)
#define W_CMD_COUNT     WL_MAC_REG(0x118)

extern void FUN_00dd4560(u8 *dst, u32 val);
extern void FUN_00dd3510(u32 a);
extern u32 FUN_00dd9ab8(WlTxObj *obj);
extern void FUN_00dda510(u32 slot);
extern void WlTx_FlushSlots(void);
extern void WlTask_Add(int prio, int id);

void WlIntr_Beacon(void)
{
    WlWork *work = WL_WORK;
    WlMacState *mac;
    WlMacCfg *cfg;
    WlTxState *tx;
    u8 *p;
    u32 stamp;
    u16 busy;
    u32 flag;
    u32 i;

    W_IF = 0x4000;
    mac = (WlMacState *)((u8 *)work + 0x344);
    cfg = (WlMacCfg *)((u8 *)work + 0x31c);
    tx = (WlTxState *)((u8 *)work + 0x42c);

    switch (mac->mode) {
    case 1:
        stamp = WL_SHARED_STAMP;
        p = tx->beacon + 0x24 + mac->unk_96;
        FUN_00dd4560(p + 8, stamp & 0xff);
        FUN_00dd4560(p + 9, (stamp >> 8) & 0xff);
        if (mac->unk_e == 1)
            W_POST_BEACON = cfg->beaconAdjust + W_POST_BEACON + 1;
        WL_WORK->unk_530 = ~WL_WORK->unk_52e | WL_WORK->unk_532;
        busy = W_TXBUSY;
        if ((busy & 0x18) || (busy & 6) == 2) {
            tx->flags &= ~2;
            WlTx_FlushSlots();
        } else {
            tx->flags |= 2;
        }
        return;
    case 2:
        if (mac->unk_12 == 0)
            W_POST_BEACON = 0xffff;
        else
            W_POST_BEACON = cfg->beaconAdjust + W_POST_BEACON + 1;
        if (mac->unk_1a == 2)
            FUN_00dd3510(2);
        /* fall through */
    case 3:
        if (mac->state != 0x40) {
            flag = 1;
        } else {
            flag = 0;
            if (mac->unk_72 == 1)
                flag = 1;
            if (mac->unk_14 != 0) {
                if (mac->unk_76 == 1 || (mac->unk_76 == 0 && mac->unk_74 == 1))
                    flag = 1;
            }
        }
        if (flag)
            W_POWER_TX |= 1;
        else
            W_POWER_TX &= ~1;
        if (W_CMD_COUNT > 10)
            W_POWER_048 = 0;

        mac->unk_72--;
        if (mac->unk_72 == 0)
            mac->unk_72 = mac->unk_70;
        if (mac->unk_76-- == 0)
            mac->unk_76 = mac->unk_74 - 1;

        for (i = 0; i < 2; i++) {
            WlTxSlot *s = &tx->slot[i];
            if (s->active != 0 && s->obj->unk_8 == 0 && FUN_00dd9ab8(s->obj) != 0) {
                FUN_00dda510(i);
                *s->status = 2;
                WlTask_Add(0, 0xe);
                tx->unk_ae++;
            }
        }
        W_TXREQ_SET = 0xd;
        break;
    }
}
