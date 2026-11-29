// decomp: module=arm7 addr=0x022d86ec name=WlWork_LoadFwBytes40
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
extern void FUN_022e2e4c(int offset, int length, void *dst);

void WlWork_LoadFwBytes40(void)
{
    unsigned short *dst = WL_WORK->fwBytes40;

    FUN_037cb774(0, dst, sizeof(WL_WORK->fwBytes40));
    FUN_022e2e4c(0x40, 1, &dst[0]);
    FUN_022e2e4c(0x41, 1, &dst[1]);
    FUN_022e2e4c(0x42, 1, &dst[2]);
    FUN_022e2e4c(0x43, 1, &dst[3]);
}
