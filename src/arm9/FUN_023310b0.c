// decomp: module=unk_autoload_0 addr=0x023310b0 name=FUN_023310b0
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern int G_023c07c4[];

int FUN_023310b0(void)
{
    int lock = OS_DisableInterrupts();
    int result = 0;
    int old = G_023c07c4[1];

    if (old != 0) {
        G_023c07c4[1] = old - 1;
        result = old;
    }

    OS_RestoreInterrupts(lock);
    return result;
}
