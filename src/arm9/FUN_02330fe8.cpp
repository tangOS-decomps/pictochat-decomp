//cpp
// decomp: module=unk_autoload_0 addr=0x02330fe8 name=FUN_02330fe8

// Runs FUN_02330c4c under the OS_DisableInterrupts/OS_RestoreInterrupts lock pair. The lock
// cookie is carried in a local across the call.

#pragma thumb on
extern "C" {
extern int OS_DisableInterrupts(void);
extern void FUN_02330c4c(void);
extern void OS_RestoreInterrupts(int);
void FUN_02330fe8(void)
{
    int v = OS_DisableInterrupts();
    FUN_02330c4c();
    OS_RestoreInterrupts(v);
}
}
