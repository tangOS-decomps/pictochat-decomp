//cpp
// decomp: module=unk_autoload_0 addr=0x02337d6c name=FUN_02337d6c

#pragma thumb on
extern "C" {
extern int OS_DisableInterrupts(int);
extern void FUN_02337e88(int);
extern void OS_RestoreInterrupts(int);

void FUN_02337d6c(int a, int b)
{
    int v = OS_DisableInterrupts(a);
    FUN_02337e88(b);
    OS_RestoreInterrupts(v);
}
}
