//cpp
// decomp: module=unk_autoload_0 addr=0x02337e08 name=SNDi_IsCommandAvailable
// verify: python tools/match.py --c src/arm9/SNDi_IsCommandAvailable.cpp --func SNDi_IsCommandAvailable --addr 0x02337e08 --size 0x30 --module unk_autoload_0 --version 2.0/sp1

// Probes the 0x04fff200 mailbox under the OS_DisableInterrupts/94 lock pair: writes
// 0x10 and reports whether anything reads back (always 1 when OS_IsRunOnDebugger
// says the channel is closed).

#pragma thumb on
extern "C" {
extern int OS_IsRunOnDebugger(void);
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
int SNDi_IsCommandAvailable(void)
{
    int s;
    int v;

    if (OS_IsRunOnDebugger() == 0) return 1;
    s = OS_DisableInterrupts();
    *(volatile unsigned int *)0x04fff200 = 0x10;
    v = *(volatile unsigned int *)0x04fff200;
    OS_RestoreInterrupts(s);
    if (v != 0) return 1;
    return 0;
}
}
