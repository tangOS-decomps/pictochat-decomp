// decomp: module=unk_autoload_0 addr=0x0233108c name=FUN_0233108c
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern int G_023c07c4[];

int FUN_0233108c(void)
{
    int lock = OS_DisableInterrupts();
    int result;
    int old = G_023c07c4[1];

    if ((unsigned int)old < 0xFFFFFFFFu) {
        G_023c07c4[1] = old + 1;
        result = old;
    }

    OS_RestoreInterrupts(lock);
    return result;
}
