// decomp: module=arm7 addr=0x022d69d0 name=WlWork_Reset
// flags: -O4,s -noThumb
#include "include/wl_work_arm7.h"

typedef struct Ctx69d0 {
    char pad[0x31c];
    int f31c;
    unsigned short f320;
} Ctx69d0;

extern Ctx69d0 *G_0380fff4;

extern void WlHw_StopRf(void);
extern void WlHw_InitRegisters(void);
extern void WlWork_ClearBufLists(void);
extern void WlWork_ResetSlotLists(void);
extern void WlParam_Reset(int a, unsigned short b);
extern void FUN_022da700(void);
extern void WlWork_ClearPendingJob(void);
extern void WlWork_InitStationTable(void);
extern void WlParam_LoadFromFirmware(void);

void WlWork_Reset(void) {
    Ctx69d0 *c;
    FUN_022d8bfc();
    WlHw_StopRf();
    WlHw_InitRegisters();
    WlWork_ClearBufLists();
    WlWork_ResetSlotLists();
    c = G_0380fff4;
    WlParam_Reset(c->f31c, c->f320);
    FUN_022da700();
    WlWork_ClearPendingJob();
    WlWork_InitStationTable();
    WlParam_LoadFromFirmware();
}
