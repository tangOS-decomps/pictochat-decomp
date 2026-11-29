// decomp: module=arm7 addr=0x022c2e40 name=WlTx_FlushSlots
// flags: -O4,s -noThumb
typedef struct WlTxSlot {
    unsigned short busy;         /* +0x00 */
    unsigned char pad0[6];
    unsigned short *frame;       /* +0x08 */
    unsigned char pad1[0x14 - 0xc];
} WlTxSlot;

typedef struct WlWork {
    unsigned char pad0[0x42c];
    WlTxSlot txSlot[3];          /* +0x42c */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern void FUN_00dda510(int slot);
extern void WlTask_Add(int prio, int id);

void WlTx_FlushSlots(void)
{
    WlTxSlot *slot = WL_WORK->txSlot;
    int pending = 0;

    FUN_00dda510(2);
    FUN_00dda510(1);
    FUN_00dda510(0);

    if (slot[2].busy) {
        if (*slot[2].frame != 0)
            pending = 1;
        else
            slot[2].busy = 0;
    }
    if (slot[1].busy) {
        if (*slot[1].frame == 0)
            slot[1].busy = 0;
        else
            pending = 1;
    }
    if (slot[0].busy) {
        if (*slot[0].frame == 0)
            slot[0].busy = 0;
        else
            pending = 1;
    }

    if (pending)
        WlTask_Add(0, 0xe);
    WlTask_Add(0, 0x14);
}
