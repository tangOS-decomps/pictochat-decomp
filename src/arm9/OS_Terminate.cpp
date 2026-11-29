//cpp
// decomp: module=unk_autoload_0 addr=0x02332290 name=OS_Terminate

// Runs OS_DisableInterrupts once and then halts the CPU forever - this never
// returns, which is why there is no epilogue after the loop.

#pragma thumb on
extern "C" {
extern void OS_DisableInterrupts(void);
extern void FUN_0233229c(void);
void OS_Terminate(void)
{
    OS_DisableInterrupts();
    for (;;) FUN_0233229c();
}
}
