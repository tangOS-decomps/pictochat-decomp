// decomp: module=unk_autoload_0 addr=0x02337d0c name=FUN_02337d0c
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern int *G_023c1960;

int FUN_02337d0c(void)
{
    int lock = OS_DisableInterrupts();
    int count = 0;
    int *p = G_023c1960;

    while (p != 0)
    {
        p = (int *)*p;
        count++;
    }

    OS_RestoreInterrupts(lock);
    return count;
}
