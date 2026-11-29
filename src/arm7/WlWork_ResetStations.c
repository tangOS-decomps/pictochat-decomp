// decomp: module=arm7 addr=0x022da52c name=WlWork_ResetStations
// flags: -O4,s -noThumb
//
// Clears every station record except entry 0 (the parent) and puts the AID
// bit masks at work+0x52c back to their idle values.

typedef struct WlStation {
    unsigned char data[0x1a];
    unsigned short unk_1a;
} WlStation;

typedef struct WlAidMasks {
    unsigned short unk_52c;         /* +0x52c */
    unsigned short activeMask;      /* +0x52e */
    unsigned short knownMask;       /* +0x530 */
    unsigned short assocMask;       /* +0x532 */
    unsigned short unk_534;         /* +0x534 */
    unsigned short unk_536;
    unsigned short unk_538;         /* +0x538 */
    unsigned short unk_53a;         /* +0x53a */
} WlAidMasks;

typedef struct WlWork {
    unsigned char pad0[0x31c];
    WlStation *stations;            /* +0x31c */
    unsigned char pad1[2];
    unsigned short stationCount;    /* +0x322 */
    unsigned char pad2[0x208];
    WlAidMasks masks;               /* +0x52c */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern void FUN_037cb774(int value, void *dst, unsigned int size);

void WlWork_ResetStations(void)
{
    WlWork *work = WL_WORK;
    WlStation *stations = work->stations;
    WlAidMasks *masks = &work->masks;
    unsigned int i;
    unsigned int count = work->stationCount;

    for (i = 1; i < count; i++) {
        FUN_037cb774(0, &stations[i], sizeof(stations[i].data));
    }
    masks->unk_52c = 1;
    masks->activeMask = 0;
    masks->knownMask = 1;
    masks->assocMask = 0xfffe;
    masks->unk_538 = 0;
    masks->unk_534 = 0;
    masks->unk_53a = 1;
}
