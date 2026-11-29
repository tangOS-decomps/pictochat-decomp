// decomp: module=arm7 addr=0x022c5504 name=OS_SetSwitchThreadCallback
// flags: -O4,s -noThumb

// Installs `p` into slot 10 of the table at G_03804f68 under the usual
// interrupt-off critical section and hands back whatever was there before.
// The interrupt state from OS_DisableInterrupts rides in r0 untouched all the way to
// OS_RestoreInterrupts, which keeps r0 out of the temp pool and pushes the argument
// and the saved old value into r5/r4.

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);

extern void *G_03804f68[];

void *OS_SetSwitchThreadCallback(void *p)
{
    int state = OS_DisableInterrupts();
    void *old = G_03804f68[10];

    G_03804f68[10] = p;
    OS_RestoreInterrupts(state);
    return old;
}
