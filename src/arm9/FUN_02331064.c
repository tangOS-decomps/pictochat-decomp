// decomp: module=unk_autoload_0 addr=0x02331064 name=FUN_02331064
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern int G_023c07c4[];

int FUN_02331064(int value)
{
    int lock = OS_DisableInterrupts();
    int old = G_023c07c4[10];
    G_023c07c4[10] = value;
    OS_RestoreInterrupts(lock);
    return old;
}
