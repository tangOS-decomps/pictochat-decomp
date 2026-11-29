//cpp
// decomp: module=unk_autoload_0 addr=0x023376b4 name=MI_SwapWord
// flags: -noThumb
extern "C" asm int MI_SwapWord(int value, int *address)
{
    swp r0, r0, [r1]
    bx lr
}
