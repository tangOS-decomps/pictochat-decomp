// flags: -O4,s
#include "include/nitro/exi/exi.h"
#include "include/os_wram_arm7.h"

#pragma push
#pragma thumb on

#define REG_EXI_RCNT (*(volatile unsigned short *)0x04000134)

void EXIi_SetBitRcnt0L(unsigned short mask, unsigned short value)
{
    REG_EXI_RCNT = (unsigned short)((~mask & REG_EXI_RCNT) | value);
}
#pragma pop

#pragma push
#pragma thumb on

void EXIi_SelectRcnt(unsigned int rcnt)
{
    FUN_037fefcc(0xc000, (unsigned short)rcnt);
}
#pragma pop
