//cpp
// decomp: module=unk_autoload_0 addr=0x02329d0c name=CommChannels_SetHostFilter

// Stores `v` into the field at +0x20 of G_023bd60c under the
// OS_DisableInterrupts/OS_RestoreInterrupts lock pair.

#pragma thumb on
extern "C" {
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern int G_023bd60c[];
void CommChannels_SetHostFilter(int v)
{
    int c = OS_DisableInterrupts();
    G_023bd60c[8] = v;
    OS_RestoreInterrupts(c);
}
}
