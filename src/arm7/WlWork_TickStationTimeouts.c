// decomp: module=arm7 addr=0x022da290 name=WlWork_TickStationTimeouts
// flags: -O4,s -noThumb

// Counts down the timeout of every live station entry (0xffff never expires).
// An associated station that runs out goes back to state 0x20 and its queued
// frames are cancelled. A parent marks it lost; then, as for a child whose own
// parent timed out, a slot from FUN_022dfed8 for the MAC gets flagged if there
// is one, otherwise a deauth goes out (the child also drops the link). The scan
// stops once every active entry has been seen.

typedef struct WlStation {
    unsigned short state;           /* +0x00 */
    unsigned char pad0[2];
    unsigned short mac[3];          /* +0x04 */
    unsigned char pad1[0xe];
    unsigned short timeout;         /* +0x18 */
    unsigned short unk_1a;
} WlStation;

typedef struct WlWork {
    unsigned char pad0[0x31c];
    WlStation *stations;            /* +0x31c */
    unsigned char pad1[2];
    unsigned short stationCount;    /* +0x322 */
    unsigned char pad2[0x2c];
    unsigned short mode;            /* +0x350 */
    unsigned char pad3[0x7a];
    unsigned short targetAid;       /* +0x3cc */
    unsigned char pad4[0x15e];
    unsigned short activeCount;     /* +0x52c */
    unsigned short activeMask;      /* +0x52e */
    unsigned short knownMask;       /* +0x530 */
    unsigned short assocMask;       /* +0x532 */
    unsigned short lostMask;        /* +0x534 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern unsigned int WlWork_GetStationState(unsigned int aid);
extern void FUN_022d9c60(unsigned short aid, unsigned int state);
extern void WlTx_CancelAid(unsigned int aid);
extern void WlWork_SetTxPendingBit(unsigned short aid, int value);
extern unsigned short *FUN_022dfed8(unsigned short *mac, int a, int b);
extern void FUN_022df098(void);
extern void WlInd_PostDeauth(unsigned short *mac, int reason);
extern void FUN_037c62c0(int value);
extern void WlWork_DropLink(void);

void WlWork_TickStationTimeouts(void)
{
    WlWork *work = WL_WORK;
    WlStation *st = &work->stations[1];
    unsigned int aid;
    unsigned int seen = 0;
    unsigned int active = work->activeCount;

    for (aid = 1; aid < work->stationCount; aid++, st++) {
        if (st->state != 0) {
            if (st->timeout != 0 && st->timeout != 0xffff) {
                st->timeout--;
                if (st->timeout == 0) {
                    if (st->state >= 0x20) {
                        unsigned int prev = WlWork_GetStationState(aid);

                        FUN_022d9c60(aid, 0x20);
                        WlTx_CancelAid(aid);
                        if (work->mode == 1) {
                            if (prev > 0x20) {
                                unsigned short *ind;

                                WL_WORK->lostMask |= 1 << aid;
                                WlWork_SetTxPendingBit(aid, 0);
                                WL_WORK->knownMask |= 1 << aid;
                                ind = FUN_022dfed8(st->mac, 1, 0);
                                if (ind != 0) {
                                    *ind = 1;
                                    FUN_022df098();
                                    seen++;
                                    continue;
                                }
                                WlInd_PostDeauth(st->mac, 1);
                            }
                        } else if (aid == work->targetAid) {
                            unsigned short *ind = FUN_022dfed8(st->mac, 1, 0);

                            if (ind != 0) {
                                *ind = 1;
                                FUN_022df098();
                                seen++;
                                continue;
                            }
                            FUN_037c62c0(0x20);
                            WlWork_DropLink();
                            WlInd_PostDeauth(st->mac, 1);
                        }
                    }
                    st->state = 0;
                    work->activeCount--;
                }
            }
            seen++;
        }
        if (seen >= active) {
            break;
        }
    }
}
