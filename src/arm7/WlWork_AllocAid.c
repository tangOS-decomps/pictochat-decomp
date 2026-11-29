// decomp: module=arm7 addr=0x022d9ecc name=WlWork_AllocAid
// flags: -O4,s -noThumb

// Gives peer table entry idx the lowest free association ID (1..15) from the
// mask at +0x53a, with the wireless interrupt masked. The first station in
// runs WlHw_OnFirstStation; WlWork_FreeStation gives the ID back. Returns the
// ID, or 0 when all are taken.

#define OS_IE_WIFI 0x01000000

typedef struct WlStation {
    unsigned short state;           /* +0x00 */
    unsigned short aid;             /* +0x02 */
    unsigned char pad04[0x1c - 0x4];
} WlStation;

typedef struct WlAidTable {
    unsigned char pad0[0xc];
    unsigned short count;           /* +0x538 */
    unsigned short used;            /* +0x53a */
} WlAidTable;

typedef struct WlStationWork {
    unsigned char pad[0x31c];
    WlStation *stations;            /* +0x31c */
} WlStationWork;

extern unsigned int FUN_037c9084(unsigned int mask);    /* OS_DisableIrqMask */
extern unsigned int FUN_037c904c(unsigned int mask);    /* OS_EnableIrqMask */
extern void WlHw_OnFirstStation(void);

unsigned int WlWork_AllocAid(int idx)
{
    WlAidTable *t = (WlAidTable *)(*(unsigned char **)0x0380fff4 + 0x52c);
    unsigned int aid;
    unsigned int bit;
    unsigned int irq;

    irq = FUN_037c9084(OS_IE_WIFI);

    for (aid = 1, bit = 2; aid < 16; aid++, bit <<= 1) {
        if (!(t->used & bit)) {
            t->used |= bit;
            t->count++;
            if (t->count == 1) {
                WlHw_OnFirstStation();
            }
            (*(WlStationWork **)0x0380fff4)->stations[idx].aid = aid;
            FUN_037c904c(irq);
            return aid;
        }
    }
    FUN_037c904c(irq);
    return 0;
}
