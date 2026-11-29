// decomp: module=unk_autoload_0 addr=0x02331554 name=OS_Init
extern void FUN_023381f8(void);
extern void OS_InitArena(void);
extern void OS_InitLock(void);
extern void OS_InitArenaEx(void);
extern void OS_InitIrqTable(void);
extern void OS_SetIrqStackChecker(void);
extern void OS_InitException(void);
extern void FUN_023376bc(void);
extern void OS_InitVAlarm(void);
extern void OSi_InitResourceOwners(void);
extern void OS_InitThread(void);
extern void OS_InitReset(void);
extern void FUN_023329cc(void);
extern void FUN_023322a8(void);
extern void FUN_023390dc(void);
extern void OSi_WaitVCount0(void);

// Start-up of the OS layer, in dependency order. The FUN_ calls are other
// SDK init routines not matched yet.
void OS_Init(void)
{
    FUN_023381f8();
    OS_InitArena();
    OS_InitLock();
    OS_InitArenaEx();
    OS_InitIrqTable();
    OS_SetIrqStackChecker();
    OS_InitException();
    FUN_023376bc();
    OS_InitVAlarm();
    OSi_InitResourceOwners();
    OS_InitThread();
    OS_InitReset();
    FUN_023329cc();
    FUN_023322a8();
    FUN_023390dc();
    OSi_WaitVCount0();
}
