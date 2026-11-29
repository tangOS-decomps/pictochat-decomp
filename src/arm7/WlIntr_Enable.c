// decomp: module=arm7 addr=0x022d98d8 name=WlIntr_Enable
// flags: -O4,s -noThumb

// Installs the wireless interrupt handler (0x037f9614, outside this module)
// for OS_IE_WIFI and unmasks that interrupt. WlIntr_Disable undoes it.

#define OS_IE_WIFI 0x01000000

extern unsigned char G_037f9614[];
extern void FUN_037c8f18(unsigned int mask, void *handler);    /* OS_SetIrqFunction */
extern unsigned int FUN_037c904c(unsigned int mask);         /* OS_EnableIrqMask */

void WlIntr_Enable(void)
{
    FUN_037c8f18(OS_IE_WIFI, G_037f9614);
    FUN_037c904c(OS_IE_WIFI);
}
