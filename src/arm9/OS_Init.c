// decomp: module=unk_autoload_0 addr=0x02331554 name=OS_Init
extern void PXI_Init(void);
extern void OS_InitArena(void);
extern void OS_InitLock(void);
extern void OS_InitArenaEx(void);
extern void OS_InitIrqTable(void);
extern void OS_SetIrqStackChecker(void);
extern void OS_InitException(void);
extern void MI_Init(void);
extern void OS_InitVAlarm(void);
extern void OSi_InitResourceOwners(void);
extern void OS_InitThread(void);
extern void OS_InitReset(void);
extern void CTRDG_Init(void);
extern void CARD_Init(void);
extern void PM_Init(void);
extern void OSi_WaitVCount0(void);

// Start-up of the OS layer, in dependency order. The FUN_ calls are other
// SDK init routines not matched yet.
void OS_Init(void)
{
    PXI_Init();
    OS_InitArena();
    OS_InitLock();
    OS_InitArenaEx();
    OS_InitIrqTable();
    OS_SetIrqStackChecker();
    OS_InitException();
    MI_Init();
    OS_InitVAlarm();
    OSi_InitResourceOwners();
    OS_InitThread();
    OS_InitReset();
    CTRDG_Init();
    CARD_Init();
    PM_Init();
    OSi_WaitVCount0();
}
