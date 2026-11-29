// decomp: module=unk_autoload_0 addr=0x023381cc name=FUN_023381cc
extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);

void *FUN_023381cc(char *base, int index)
{
    SNDi_LockMutex();
    unsigned int v = *(unsigned int *)(base + index * 4 + 0x3c);
    void *result;

    if (v != 0) {
        if (v < 0x02000000) {
            result = base + v;
        } else {
            result = (void *)v;
        }
    } else {
        result = 0;
    }

    SNDi_UnlockMutex();
    return result;
}
