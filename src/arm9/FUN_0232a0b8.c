// decomp: module=unk_autoload_0 addr=0x0232a0b8 name=FUN_0232a0b8
#pragma thumb on
extern int FUN_02329c00(void);
extern void Comm_SetupScanParam(void);
extern int WM_StartScan(void (*)(void), int);
extern void FUN_02329bd8(int);
extern void FUN_0232a0e4(void);
extern int G_023bd60c[];

void FUN_0232a0b8(void)
{
    if (FUN_02329c00() == 0 && (Comm_SetupScanParam(), WM_StartScan(FUN_0232a0e4, G_023bd60c[6]) != 2))
        FUN_02329bd8(0xc);
}
