//cpp
// decomp: module=unk_autoload_0 addr=0x0232ca20 name=FUN_0232ca20

// Returns 0x8000 when WMi_CheckInitialized reports busy, otherwise the halfword at
// 0x02fffcfa.

#pragma thumb on
extern "C" {
extern int WMi_CheckInitialized(void);
unsigned short FUN_0232ca20(void)
{
    if (WMi_CheckInitialized() != 0) return 0x8000;
    return *(unsigned short *)0x02fffcfa;
}
}
