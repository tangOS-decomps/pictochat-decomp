// decomp: module=unk_autoload_0 addr=0x0233014c name=NNSi_SndArcStrmFreeCommand
#pragma thumb on

extern int OS_DisableInterrupts(int);
extern void FUN_0232e0ac(void *, int);
extern void OS_RestoreInterrupts(int);

void NNSi_SndArcStrmFreeCommand(int a)
{
    int v = OS_DisableInterrupts(a);
    FUN_0232e0ac((void *)0x023BF05C, a);
    OS_RestoreInterrupts(v);
}
