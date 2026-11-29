//cpp
// decomp: module=unk_autoload_0 addr=0x0232b9cc name=CommPort_SetReceiveCallback
#pragma thumb on
extern "C" {
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern int G_023bd814[];
void CommPort_SetReceiveCallback(int v)
{
    int c = OS_DisableInterrupts();
    G_023bd814[15] = v;
    OS_RestoreInterrupts(c);
}
}
