// decomp: module=arm7 addr=0x022d98fc name=WlIntr_Disable
// flags: -O4,s -noThumb

// Masks OS_IE_WIFI and removes the wireless interrupt handler that
// WlIntr_Enable installed.

#define OS_IE_WIFI 0x01000000

extern void FUN_037c8f18(unsigned int mask, void *handler);    /* OS_SetIrqFunction */
extern unsigned int FUN_037c9084(unsigned int mask);         /* OS_DisableIrqMask */

void WlIntr_Disable(void)
{
    FUN_037c9084(OS_IE_WIFI);
    FUN_037c8f18(OS_IE_WIFI, 0);
}
