// decomp: module=arm7 addr=0x022c7550 name=EXIi_SelectRcnt
// flags: -O4,s
#include "include/os_wram_arm7.h"
#include "include/nitro/exi/exi.h"

#pragma thumb on

void EXIi_SelectRcnt(unsigned int rcnt)
{
    FUN_037fefcc(0xc000, (unsigned short)rcnt);
}
