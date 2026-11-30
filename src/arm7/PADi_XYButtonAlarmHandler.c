// decomp: module=arm7 addr=0x022c72b0 name=PADi_XYButtonAlarmHandler
// flags: -O4,s

// Samples the X/Y buttons and the lid switch into the shared button word.

#include "include/nitro/exi/exi.h"
#include "include/nitro/pad/pad.h"

#pragma thumb on

#define REG_EXTKEYIN        (*(volatile unsigned short *)0x04000136)
#define HW_BUTTON_XY_BUF    (*(volatile unsigned short *)0x02ffffa8)

void PADi_XYButtonAlarmHandler(void *arg)
{
    unsigned short fold = 0;
    unsigned short xy;

    EXIi_SelectRcnt(0x8000);
    xy = REG_EXTKEYIN;
    if (xy & 0x80)
        fold = 0x8000;
    HW_BUTTON_XY_BUF = (unsigned short)(((xy & 0xb) << 10) | fold);
}
