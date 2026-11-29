// decomp: module=arm7 addr=0x022c59c8 name=OS_Init
// flags: -O4,s -noThumb
// ARM7 subsystem bring-up: calls each init entry point in a fixed order and
// finishes with the "init complete" notifier.  FUN_022c59fc and FUN_022c5a08
// are the ARM->Thumb veneers the linker parked immediately after this
// function; their real targets are the Thumb entries 0x037fed78 and
// 0x03803f50 (see lever 5 - the reloc resolves to the veneer, not the entry).
extern void FUN_022c59fc(void);
extern void OS_InitArena(void);
extern void OS_InitLock(void);
extern void OS_InitIrqTable(void);
extern void OS_InitException(void);
extern void OS_InitTick(void);
extern void OS_InitAlarm(void);
extern void OS_InitThread(void);
extern void OS_InitReset(void);
extern void FUN_022c5a08(void);

void OS_Init(void) {
    FUN_022c59fc();
    OS_InitArena();
    OS_InitLock();
    OS_InitIrqTable();
    OS_InitException();
    OS_InitTick();
    OS_InitAlarm();
    OS_InitThread();
    OS_InitReset();
    FUN_022c5a08();
}
