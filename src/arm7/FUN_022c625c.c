// decomp: module=arm7 addr=0x022c625c name=FUN_022c625c
// flags: -O4,s -noThumb

typedef unsigned long long OSTick;

/* Tick module statics: init flag, then the 48-bit overflow counter. */
typedef struct OSiTickStatics {
    unsigned short useTick;
    unsigned short pad;
    int unk04;
    volatile OSTick tickCounter;
} OSiTickStatics;

extern OSiTickStatics G_038051f0;

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);

#define REG_TM0CNT_L    (*(volatile unsigned short *)0x04000100)
#define REG_IF          (*(volatile unsigned int *)0x04000214)
#define OS_IE_TIMER0    0x8

OSTick FUN_022c625c(void)
{
    int enabled = OS_DisableInterrupts();
    volatile unsigned short countL;
    volatile OSTick countH;

    countL = REG_TM0CNT_L;
    countH = G_038051f0.tickCounter & 0xffffffffffffULL;

    /* An overflow that is raised but not yet serviced still counts. */
    if ((REG_IF & OS_IE_TIMER0) && !(countL & 0x8000)) {
        countH++;
    }
    OS_RestoreInterrupts(enabled);
    return (countH << 16) | countL;
}
