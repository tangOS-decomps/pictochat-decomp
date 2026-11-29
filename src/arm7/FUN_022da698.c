// decomp: module=arm7 addr=0x022da698 name=FUN_022da698
// flags: -O4,s -noThumb

// Always returns 3. Nothing in arm7 calls it directly, so it is most likely
// a table entry for a command this build does not handle.

int FUN_022da698(void)
{
    return 3;
}
