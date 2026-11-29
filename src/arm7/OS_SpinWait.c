// decomp: module=arm7 addr=0x022c6da4 name=OS_SpinWait
// flags: -O4,s -noThumb

extern void FUN_037fb7b8(int count);  /* SVC_WaitByLoop (WRAM) */

void OS_SpinWait(int cycles)
{
    FUN_037fb7b8(cycles / 4);
}
