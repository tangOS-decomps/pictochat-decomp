// decomp: module=arm7 addr=0x022c1ce4 name=WlIntr_Beacon
// flags: -O4,s -noThumb

// Beacon-timeslot interrupt (W_IF bit 14). In mode 1 it stamps the outgoing
// beacon frame, re-arms the post-beacon timer and decides whether the TX
// slots must be flushed; in modes 2 and 3 it updates the power-save state,
// counts down the two beacon-interval counters and restarts any of the two
// TX slots that are ready.
#include "include/wl_work_arm7.h"
#include "include/wl_mac_regs.h"

#define WL_SHARED_STAMP (*(volatile u16 *)0x0380fff0)
#define W_TXBUSY        WL_MAC_REG(0x0b6)
#define W_CMD_COUNT     WL_MAC_REG(0x118)

// The driver frame a TX slot was loaded from.
typedef struct WlTxFrame {
    unsigned char pad[8];
    u16 status;             /* +0x8 */
} WlTxFrame;

extern void FUN_00dd4560(u8 *dst, u32 val);
extern void FUN_00dd3510(u32 a);
extern u32 FUN_00dd9ab8(WlTxFrame *frame);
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
    mac = &work->mac;
    cfg = &work->cfg;
    tx = &work->tx;

    switch (mac->mode) {
    case 1:
        stamp = WL_SHARED_STAMP;
        p = (u8 *)tx->slot[WL_TX_SLOT_BEACON].macFrame->body + mac->beaconTimOffset;
        FUN_00dd4560(p + 8, stamp & 0xff);
        FUN_00dd4560(p + 9, (stamp >> 8) & 0xff);
        if (mac->powerMgtMode == 1)
            W_POST_BEACON = cfg->beaconAdjust + W_POST_BEACON + 1;
        WL_WORK->masks.knownMask = ~WL_WORK->masks.activeMask | WL_WORK->masks.assocMask;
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
            if (mac->dtimCount == 1)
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

        mac->dtimCount--;
        if (mac->dtimCount == 0)
            mac->dtimCount = mac->dtimPeriod;
        if (mac->unk_76-- == 0)
            mac->unk_76 = mac->unk_74 - 1;

        for (i = 0; i < 2; i++) {
            WlTxSlot *s = &tx->slot[i];
            if (s->active != 0 && s->frame->status == 0 && FUN_00dd9ab8(s->frame) != 0) {
                FUN_00dda510(i);
                s->macFrame->status = 2;
                WlTask_Add(0, 0xe);
                tx->requeueCount++;
            }
        }
        W_TXREQ_SET = 0xd;
        break;
    }
}
