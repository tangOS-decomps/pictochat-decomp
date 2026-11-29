// decomp: module=unk_autoload_0 addr=0x02329600 name=CommQueue_SyncWritten
#pragma thumb on
extern unsigned char G_023bd5c0[];
extern void *OS_DisableInterrupts(void *);
extern void OS_RestoreInterrupts(void *);

void CommQueue_SyncWritten(void)
{
    unsigned char v = G_023bd5c0[1];
    void *p = OS_DisableInterrupts(G_023bd5c0);
    if (v < G_023bd5c0[0]) v = v + 6;
    G_023bd5c0[3] = v - G_023bd5c0[0];
    OS_RestoreInterrupts(p);
}
