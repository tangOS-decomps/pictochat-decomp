//cpp
// decomp: module=unk_autoload_0 addr=0x0232b9cc name=FUN_0232b9cc
#pragma thumb on
extern "C" {
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern int G_023bd814[];
void FUN_0232b9cc(int v)
{
    int c = OS_DisableInterrupts();
    G_023bd814[15] = v;
    OS_RestoreInterrupts(c);
}
}
