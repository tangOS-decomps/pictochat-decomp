// decomp: module=unk_autoload_0 addr=0x023382ac name=FUN_023382ac
#pragma thumb on

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void *G_023C34A8[];

void FUN_023382ac(int idx, void *fn)
{
    unsigned int *mask = (unsigned int *)0x02fffc00;
    int state;

    state = OS_DisableInterrupts();
    G_023C34A8[idx] = fn;
    if (fn != 0) {
        mask[0xe2] |= 1 << idx;
    } else {
        mask[0xe2] &= ~(1 << idx);
    }
    OS_RestoreInterrupts(state);
}
