// decomp: module=arm7 addr=0x022d86ec name=WlWork_LoadRfInfo
// flags: -O4,s -noThumb
//
// Clears the 8-halfword table at work+0x5f8 and fills its first four slots
// with one firmware byte each, from offsets 0x40..0x43.

typedef struct WlWork {
    unsigned char pad0[0x5f8];
    unsigned short fwBytes40[8];    /* +0x5f8 */
} WlWork;

#define WL_WORK (*(WlWork **)0x0380fff4)

extern void FUN_037cb774(int value, void *dst, unsigned int size);
extern void WlWork_ReadFirmwareData(int offset, int length, void *dst);

void WlWork_LoadRfInfo(void)
{
    unsigned short *dst = WL_WORK->fwBytes40;

    FUN_037cb774(0, dst, sizeof(WL_WORK->fwBytes40));
    WlWork_ReadFirmwareData(0x40, 1, &dst[0]);
    WlWork_ReadFirmwareData(0x41, 1, &dst[1]);
    WlWork_ReadFirmwareData(0x42, 1, &dst[2]);
    WlWork_ReadFirmwareData(0x43, 1, &dst[3]);
}
