// decomp: module=arm7 addr=0x022c7204 name=MI_SwapWord
asm int MI_SwapWord(int param_1, int *param_2)
{
    swp r0, r0, [r1]
    bx lr
}
