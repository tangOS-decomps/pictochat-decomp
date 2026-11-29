// decomp: module=arm7 addr=0x022d91ec name=WlWork_Release
// flags: -O4,s -noThumb

// Teardown: removes the wireless interrupt, returns the two blocks at +0x318
// and +0x3e0 (the game info buffer) to the heap at +0x188 (their headers sit
// 0xc bytes below the pointers), then calls 0x037c9920.

typedef struct WlReleaseWork {
    unsigned char pad000[0x188];
    unsigned char heap[0x318 - 0x188];  /* +0x188 */
    unsigned char *block318;            /* +0x318 */
    unsigned char pad31c[0x3e0 - 0x31c];
    unsigned char *gameInfoBuf;         /* +0x3e0 */
} WlReleaseWork;

extern void WlIntr_Disable(void);
extern void FUN_037c5998(void *heap, void *block);
extern void FUN_037c9920(void);

void WlWork_Release(void)
{
    WlReleaseWork *w = *(WlReleaseWork **)0x0380fff4;

    WlIntr_Disable();
    FUN_037c5998(w->heap, (*(WlReleaseWork **)0x0380fff4)->block318 - 0xc);
    FUN_037c5998(w->heap, (*(WlReleaseWork **)0x0380fff4)->gameInfoBuf - 0xc);
    FUN_037c9920();
}
