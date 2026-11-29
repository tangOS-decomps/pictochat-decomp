// decomp: module=arm7 addr=0x022c6dbc name=OS_WaitIrq
// flags: -O4,s -noThumb

// Halts until one of irqFlags shows up in the irq check word (0x0380fff8),
// with IME forced on meanwhile; optionally clears the flags first.

extern int OS_DisableInterrupts(void);
extern int OS_RestoreInterrupts(int state);
extern int OS_EnableInterrupts(void);
extern void FUN_022c5540(void);  /* veneer to SVC_Halt */

#define REG_IME             (*(volatile unsigned short *)0x04000208)
#define OS_IRQ_CHECK_FLAG   (*(volatile unsigned int *)0x0380fff8)

void OS_WaitIrq(int clear, unsigned int irqFlags)
{
    int e = OS_DisableInterrupts();
    unsigned short ime = REG_IME;
    REG_IME = 1;

    if (clear)
        OS_IRQ_CHECK_FLAG &= ~irqFlags;
    while (!(irqFlags & OS_IRQ_CHECK_FLAG)) {
        FUN_022c5540();
        (void)OS_EnableInterrupts();
        (void)OS_DisableInterrupts();
    }
    OS_IRQ_CHECK_FLAG &= ~irqFlags;
    {
        unsigned short old = REG_IME;
        REG_IME = ime;
        (void)old;
    }
    OS_RestoreInterrupts(e);
}
