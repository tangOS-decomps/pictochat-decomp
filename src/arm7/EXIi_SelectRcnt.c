// decomp: module=arm7 addr=0x022c7550 name=EXIi_SelectRcnt
// flags: -O4,s

#pragma thumb on

extern void FUN_037fefcc(unsigned short mask, unsigned short value);  /* EXIi_SetBitRcnt0L (WRAM) */

void EXIi_SelectRcnt(unsigned int rcnt)
{
    FUN_037fefcc(0xc000, (unsigned short)rcnt);
}
