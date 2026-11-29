//cpp
// decomp: module=unk_autoload_0 addr=0x02332290 name=FUN_02332290

// Runs OS_DisableInterrupts once and then calls FUN_0233229c forever - this never
// returns, which is why there is no epilogue after the loop.

#pragma thumb on
extern "C" {
extern void OS_DisableInterrupts(void);
extern void FUN_0233229c(void);
void FUN_02332290(void)
{
    OS_DisableInterrupts();
    for (;;) FUN_0233229c();
}
}
