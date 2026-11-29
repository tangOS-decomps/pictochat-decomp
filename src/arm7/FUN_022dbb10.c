// decomp: module=arm7 addr=0x022dbb10 name=FUN_022dbb10
// flags: -O4,s -noThumb
//
// Passes +0x3c6 of the ARM7 state block to the routine behind 0x0230f18c.

extern void FUN_0230f18c(void *p);

void FUN_022dbb10(void)
{
    FUN_0230f18c(*(unsigned char **)0x0380fff4 + 0x3c6);
}
