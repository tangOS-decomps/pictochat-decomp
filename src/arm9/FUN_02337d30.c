// decomp: module=unk_autoload_0 addr=0x02337d30 name=FUN_02337d30
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern int G_023c1960[];

int FUN_02337d30(void)
{
    int lock = OS_DisableInterrupts();
    int count = 0;
    int *p = (int *)G_023c1960[2];

    while (p != 0)
    {
        p = (int *)*p;
        count++;
    }

    OS_RestoreInterrupts(lock);
    return count;
}
