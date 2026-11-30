// decomp: module=arm7 addr=0x022c753c name=EXIi_SetBitRcnt0L
// flags: -O4,s
#include "include/nitro/exi/exi.h"

#pragma thumb on

#define REG_EXI_RCNT (*(volatile unsigned short *)0x04000134)

void EXIi_SetBitRcnt0L(unsigned short mask, unsigned short value)
{
    REG_EXI_RCNT = (unsigned short)((~mask & REG_EXI_RCNT) | value);
}
