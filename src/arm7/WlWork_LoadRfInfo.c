// decomp: module=arm7 addr=0x022d86ec name=WlWork_LoadRfInfo
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

//
// Clears the 8-halfword table at work+0x5f8 and fills its first four slots
// with one firmware byte each, from offsets 0x40..0x43.

extern void FUN_037cb774(int value, void *dst, unsigned int size);
extern void WlWork_ReadFirmwareData(int offset, int length, void *dst);

void WlWork_LoadRfInfo(void)
{
    u16 *dst = &WL_WORK->rf.rfType;

    FUN_037cb774(0, dst, sizeof(WL_WORK->rf));
    WlWork_ReadFirmwareData(0x40, 1, &dst[0]);
    WlWork_ReadFirmwareData(0x41, 1, &dst[1]);
    WlWork_ReadFirmwareData(0x42, 1, &dst[2]);
    WlWork_ReadFirmwareData(0x43, 1, &dst[3]);
}
