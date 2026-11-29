// decomp: module=arm7 addr=0x022d89e4 name=WlHw_Wait
// flags: -O4,s -noThumb

// Busy-waits through a routine outside this module (0x037fb664); the radio
// bring-up code calls it with 5000 and 1500 between register writes.

extern void FUN_037fb664(unsigned int count, void *arg);
extern unsigned char G_0230bc88[];

void WlHw_Wait(unsigned int count)
{
    FUN_037fb664(count, G_0230bc88);
}
