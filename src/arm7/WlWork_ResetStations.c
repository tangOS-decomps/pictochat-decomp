// decomp: module=arm7 addr=0x022da52c name=WlWork_ResetStations
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

//
// Clears every station record except entry 0 (the parent) and puts the AID
// bit masks at work+0x52c back to their idle values.

typedef struct WlStation {
    unsigned char data[0x1a];
    unsigned short unk_1a;
} WlStation;

extern void FUN_037cb774(int value, void *dst, unsigned int size);

void WlWork_ResetStations(void)
{
    WlWork *work = WL_WORK;
    WlStation *stations = work->cfg.stations;
    WlAidMasks *masks = &work->masks;
    unsigned int i;
    unsigned int count = work->cfg.stationCount;

    for (i = 1; i < count; i++) {
        FUN_037cb774(0, &stations[i], sizeof(stations[i].data));
    }
    masks->activeCount = 1;
    masks->activeMask = 0;
    masks->knownMask = 1;
    masks->assocMask = 0xfffe;
    masks->unk_0c = 0;
    masks->lostMask = 0;
    masks->unk_0e = 1;
}
