// decomp: module=arm7 addr=0x022d89d8 name=FUN_022d89d8
// flags: -O4,s -noThumb

// Clears the word it is given. Nothing in arm7 calls it directly.

void FUN_022d89d8(int *p)
{
    *p = 0;
}
